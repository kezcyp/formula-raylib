#include "include\raylib.h"
#include <stdio.h>
#include <math.h>

#define BACKGROUND (Color){24,  24, 24, 255} 
#define FOREGROUND (Color){255, 80, 80, 255} 
#define WIDTH      800
#define HEIGHT     800
#define POINT_SIZE 10, 10

#define FPS 60

/* cube */
#include "cube.h"

/* penger */
// #include "penger.h"

/* stozek */
// #include "triangle.h"

void point(Vector2 rec1, Vector2 rec2, float thick, Color color) {
    Vector2 startpos1 = {rec1.x, rec1.y};
    Vector2 startpos2 = {rec2.x, rec2.y};
    DrawLineEx(startpos1, startpos2, thick, color);
}

Vector2 screen(Vector2 screenxy) {
    screenxy.x = (screenxy.x + 1) /2*WIDTH;
    screenxy.y = (1 -(screenxy.y + 1)/2)*HEIGHT;
    return screenxy;
}

Vector2 project(Vector3 a) {
    return (Vector2){a.x/a.z, a.y/a.z};
}

Vector3 translate_z(Vector3 a, int dz) {
    return (Vector3){a.x, a.y, a.z + dz};    
}

Vector3 rotate_xz(Vector3 a, float angle) {
    const float c = cos(angle);
    const float s = sin(angle);
    return (Vector3){
        a.x*c-a.z*s, 
        a.y, 
        a.x*s+a.z*c
    };
}

int dz = 1;
float angle = 1;
float dt = M_PI/FPS;

// float speed = 0;
float speed = 0.5;

int state = 0; 

int main(void) {
    InitWindow(WIDTH, HEIGHT, "Raylib 3D formula");
    SetTargetFPS(FPS);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BACKGROUND);

        
        if (state == 0) 
            angle += speed*dt;
        else
            angle += -(speed*dt);
    
        for (int i = 0; i < POINTS; i++) {
            Vector2 a = screen(project(translate_z(rotate_xz(points[i], angle), dz)));
            DrawRectangleV((Vector2){a.x - 10/2, a.y - 10/2}, (Vector2){10, 10}, FOREGROUND);
        }

        for (int i = 0; i < (sizeof(lines)/sizeof(lines[0])); i++) {
            for (int j = 0; j < (sizeof(lines[i])/sizeof(lines[i][0])); j++) {
                int lineslength = sizeof(lines[i])/sizeof(lines[i][0]);
                Vector2 a = screen(project(translate_z(
                                rotate_xz(points[lines[i][j]], angle), dz)));
                Vector2 b = screen(project(translate_z(
                                rotate_xz(points[lines[i][(j+1)%lineslength]], angle), dz)));
                DrawLineEx(
                a,
                b,
                2, 
                FOREGROUND
                );
            }
            printf("\n");
        }

        if (IsKeyDown(KEY_A)) {
            speed += 0.1;
        }
        else if (IsKeyDown(KEY_D)) {
                speed -= 0.1;
        }
        else if (IsKeyPressed(KEY_F)) {
            if (state == 0)
                state = 1;
            else
                state = 0;
        }


        DrawText(TextFormat("angle: %f", angle), 0, 20, 20, WHITE);
        DrawText(TextFormat("speed: %f", speed), 0, 40, 20, WHITE); 
        

        DrawFPS(0, 0);
        EndDrawing();
    }
    CloseWindow();

}
