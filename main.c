#include <math.h>
#include <stdbool.h>
#include <stdlib.h>
#include "tigr.h"

#define w 900
#define h 700
#define maxPlanes 3
#define maxBullet 10
int score = 0;
int lives = 5;
float angle = 0;
float speed = 0.01f;
float radius = 320;
float centerX = w / 2;
float centerY = h / 2;
int level = 1;
int nextSpeed = 2;
bool overheated = false;
int shotcount = 10;
float cooldown = 0.00f;
int mouseX, mouseY;
int mouseclick;
bool mouseWasPressed = false;

typedef struct {
  float x, y;
  float moveX, moveY;
  bool active;
} Bullet;

typedef struct {
  int x, y;
  bool active;
  bool inZone;
  float speed;
} Plane;

bool distance(Tigr* screen, float x, float y) {
  float dx = x - centerX;
  float dy = y - centerY;
  return sqrt(dx * dx + dy * dy) < radius;
}

void spawnPlane(Plane* p) {
  if (lives <= 0) return;
  for (int i = 0; i < maxPlanes; i++) {
    if (!p[i].active) {
      (p + i)->active = true;
      (p + i)->x = -50;
      (p + i)->y = 100 + rand() % (h - 200);
      if(score<5){
        (p + i)->speed = 1.5f + (rand() % nextSpeed);
      }else if(score >= 5){
        nextSpeed++;
        (p + i)->speed = 1.5 + (rand() % nextSpeed);
        score = 0;
        level++;
        lives++;
      }
      break;
    }
  }
}

void drawPlane(Tigr* screen, Plane* p) {
  if (p->active) {
    p->x += p->speed;
    if (p->x > w) {
      p->active = false;
      lives--;
    }
    p->inZone = distance(screen, p->x, p->y);
    TPixel color;
    if (p->inZone) {
      color = tigrRGB(255, 0, 0);
    } else {
      color = tigrRGB(255, 255, 255);
    }
    tigrLine(screen, p->x - 30, p->y, p->x + 20, p->y, color);
    tigrLine(screen, p->x, p->y - 15, p->x, p->y + 15, color);
    tigrFillCircle(screen, p->x, p->y, 3, color);
    tigrLine(screen, p->x - 30, p->y, p->x - 40, p->y - 10, color);
    tigrLine(screen, p->x - 30, p->y, p->x - 40, p->y + 10, color);
  }
}
void spawnbullets(Bullet* bullets){
    for(int i = 0; i < maxBullet; i++){
        if(!bullets[i].active){
            bullets[i].x = centerX;
            bullets[i].y = centerY;
            bullets[i].active = true;
            float dx = mouseX - centerX;
            float dy = mouseY - centerY;
            float distance = sqrt(dx*dx + dy*dy);   
            if (distance > 0) {
                float bulletspeed = 9.0f;
                bullets[i].moveX = (dx / distance) * bulletspeed;
                bullets[i].moveY = (dy / distance) * bulletspeed;
            }
            shotcount--;
            if(shotcount == 0){
              overheated = true;
              cooldown = 2.5f; 
            }
            break; 
        }
    }
}

void drawBullet(Tigr* screen, Bullet* bullets) {
  for (int i = 0; i < maxBullet; i++) {
    if (bullets[i].active) {
      bullets[i].x += bullets[i].moveX;
      bullets[i].y += bullets[i].moveY;
      tigrFillCircle(screen, bullets[i].x, bullets[i].y, 4, tigrRGB(255, 0, 0));
      if (bullets[i].x < 0 || bullets[i].x > w || bullets[i].y < 0 ||
          bullets[i].y > h) {
        bullets[i].active = false;
      }
    }
  }
}

void checkShooting(Plane* p, Bullet* bullets) {
  if (p->active && p->inZone) {
    if (bullets->active) {
      if (bullets->x > p->x - 30 && bullets->x < p->x + 20 &&
          bullets->y > p->y - 15 && bullets->y < p->y + 15) {
        p->active = false;
        bullets->active = false;
        score++;
      }
    }
  }
}
void gameStatus(Tigr* screen, Plane* planes) {
  tigrPrint(screen, tfont, 5, 20, tigrRGB(255, 0, 0), "DETECTED ZONE");
  tigrPrint(screen, tfont, 5, 40, tigrRGB(0, 255, 0), "Score: %d", score);
  if (lives > 0) {
    spawnPlane(planes);
    tigrPrint(screen, tfont, 5, 60, tigrRGB(0, 255, 0), "Lives: %d", lives);
  } else {
    tigrPrint(screen, tfont, 5, 60, tigrRGB(255, 0, 0), "Lives: 0");
    tigrPrint(screen, tfont, w / 2 - 25, h / 2 - 50, tigrRGB(255, 0, 0),
    "GAME OVER");
  }
  if (overheated) {
    tigrPrint(screen, tfont, 5, 80, tigrRGB(255, 165, 0),
    "Overheated! Cooling down...");
  } else {
    tigrPrint(screen, tfont, 5, 80, tigrRGB(0, 255, 255), "Shots Remaining: %d",
    shotcount);
  }
  tigrPrint(screen, tfont, 5, 100, tigrRGB(255, 165, 0), "Level: %d", level);
  if (cooldown > 0) {
    cooldown -= 0.016f;
    if (cooldown <= 0) {
      overheated = false;
      shotcount = 20;
    }
  }
}
int main() {
  Plane planes[maxPlanes];
  for (int i = 0; i < maxPlanes; i++) {
    planes[i].active = false;
    planes[i].x = 0;
    planes[i].y = 0;
    planes[i].inZone = false;
  }
  Bullet bullet[maxBullet];
  for (int i = 0; i < maxBullet; i++) {
    bullet[i].active = false;
  }
  Tigr* screen = tigrWindow(w, h, "Detected Zone", 0);
  while (!tigrClosed(screen)) {
    tigrClear(screen, tigrRGB(0, 0, 0));
    tigrCircle(screen, centerX, centerY, radius, tigrRGB(0, 255, 0));
    tigrCircle(screen, centerX, centerY, radius / 2, tigrRGB(0, 100, 0));
    tigrFillCircle(screen, centerX, centerY, 8, tigrRGB(0, 255, 0));
    tigrMouse(screen, &mouseX, &mouseY, &mouseclick);
    angle += speed;
    float x = centerX + radius * cos(angle);
    float y = centerY + radius * sin(angle);
    tigrLine(screen, centerX, centerY, x, y, tigrRGB(0, 255, 0));
    gameStatus(screen, planes);
    for (int i = 0; i < maxPlanes; i++) {
      if (planes[i].active) {
        drawPlane(screen, &planes[i]);
      }
    }
    if (mouseclick == 1 && !mouseWasPressed && lives > 0 && !overheated) {
      spawnbullets(bullet);
    }
    mouseWasPressed = (mouseclick == 1);
    drawBullet(screen, bullet);
    for (int i = 0; i < maxPlanes; i++) {
      checkShooting(&planes[i], bullet);
    }
    tigrUpdate(screen);
  }
  tigrFree(screen);
  return 0;
}