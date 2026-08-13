#include <iostream>
#include <cmath>
#include <cstring> // this is for memset
#include <unistd.h>// this is for usleep 

float A, B, C; 
int width = 80, height = 24; 
int distancefromCamera = 60; 
int xp, yp; 
float K1 = 40;
int idx;

float cubeWidth = 10;
float zBuffer[80 * 24]; 
char buffer[80 * 24];   
int backGroundASCII = ' '; 
float incrementspeed = 0.25; // Smooth face density

float x, y, z; 
float ooz;

// standard 3D Euler Angle Rotation Matrix (Rigid Body Rotation)
float calculateX(float i, float j, float k) {
    return i * cos(B) * cos(C) + 
           j * (sin(A) * sin(B) * cos(C) - cos(A) * sin(C)) + 
           k * (cos(A) * sin(B) * cos(C) + sin(A) * sin(C));
}   

float calculateY(float i, float j, float k) {
    return i * cos(B) * sin(C) + 
           j * (sin(A) * sin(B) * sin(C) + cos(A) * cos(C)) + 
           k * (cos(A) * sin(B) * sin(C) - sin(A) * cos(C));
}

float calculateZ(float i, float j, float k) {
    return -i * sin(B) + 
           j * sin(A) * cos(B) + 
           k * cos(A) * cos(B);
}

void calculateforSurface(float cubeX, float cubeY, float cubeZ, int ch) {
    x = calculateX(cubeX, cubeY, cubeZ);
    y = calculateY(cubeX, cubeY, cubeZ);
    z = calculateZ(cubeX, cubeY, cubeZ) + distancefromCamera;
    ooz = 1.0f / z;

    xp = (int)(width / 2 + K1 * ooz * x * 2.0f);
    yp = (int)(height / 2 + K1 * ooz * y);

    idx = xp + yp * width;
    if (idx >= 0 && idx < width * height) {
        if (ooz > zBuffer[idx]) {
            zBuffer[idx] = ooz;
            buffer[idx] = ch;
        }
    }
}

int main() {
    printf("\x1b[2J"); // Clear screen
    while(1) {
        memset(buffer, backGroundASCII, width * height);
        memset(zBuffer, 0, sizeof(zBuffer));
        
        for(float cubeX = -cubeWidth; cubeX < cubeWidth; cubeX += incrementspeed) {
            for(float cubeY = -cubeWidth; cubeY < cubeWidth; cubeY += incrementspeed) {
                // FIXED: Each face is now mapped onto a true 2D grid plane
                calculateforSurface(cubeX, cubeY, -cubeWidth, '@'); // Back
                calculateforSurface(cubeWidth, cubeY, cubeX, '$');   // Right
                calculateforSurface(-cubeWidth, cubeY, cubeX, '~');  // Left
                calculateforSurface(cubeX, cubeWidth, cubeY, '#');   // Top
                calculateforSurface(cubeX, -cubeWidth, cubeY, ';');  // Bottom
                calculateforSurface(cubeX, cubeY, cubeWidth, '+');   // Front
            }
        }
        
        printf("\x1b[H"); // Reset cursor position
        
        for (int row = 0; row < height; row++) {
            for (int col = 0; col < width; col++) {
                putchar(buffer[row * width + col]);
            }
            putchar('\n');
        }
        
        fflush(stdout);
        
        // Smooth rotation increments
        A += 0.03;
        B += 0.03;
        C += 0.01;
        usleep(16000); // 60 FPS
    }

    return 0;
}