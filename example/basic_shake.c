#include "../include/leafy_raylib.h"
#include <raylib.h>

int main(void) {
    InitWindow(800, 450, "Leafy Screen Shake Example");
    SetTargetFPS(60);

    // Player and obstacle
    Rectangle player = lf_rect(100, 200, 40, 40);
    Rectangle wall   = lf_rect(400, 200, 40, 40);
    LF_Flash flash = lf_flash_create(0.2f,BLUE);

    Vector2 velocity = { 200.0f, 0.0f };

    // Camera
    Camera2D camera = lf_camera_follow(lf_rect_center(player), 1.0f);

    // Screen shake (inactive initially)
    LF_ScreenShake shake = lf_screenshake_create(0.0f, 0.0f);

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        // Move player
        player.x += velocity.x * dt;

        // Collision → trigger screen shake
        if (lf_rect_overlap(player, wall)) {
            velocity.x = -velocity.x; // bounce back
            shake = lf_screenshake_create(12.0f, 0.25f);
            lf_flash_draw(&flash,dt);
        }

        // Camera follow player
        camera.target = lf_rect_center(player);

        // Apply screen shake
        Vector2 shake_offset = lf_screenshake_update(&shake, dt);
        camera.target = Vector2Add(camera.target, shake_offset);
        
        // Draw
        BeginDrawing();
        ClearBackground(RAYWHITE);

        lf_camera_begin(camera);

        DrawRectangleRec(player, BLUE);
        DrawRectangleRec(wall, RED);

        lf_camera_end();

        DrawText("Rectangles collide → screen shakes", 10, 10, 20, DARKGRAY);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
