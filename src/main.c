#define RAYGUI_IMPLEMENTATION
#include "raylib.h"
#include "raygui.h"
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

int main(int argc, char **argv) {
  InitWindow(800, 600, "Audio Visualizer [Raylib]");
  InitAudioDevice();

  // Check if audio device initialized successfully
  if (!IsAudioDeviceReady()) {
    printf("Failed to initialize audio device!\n");
    CloseWindow();
    return 1;
  }

  char *filename = "assets/ok.wav";

  // Optional: Use command line argument if provided
  if (argc > 1) {
    filename = argv[1];
  }

  Music music = LoadMusicStream(filename);

  // Check if music loaded successfully
  if (!IsMusicValid(music)) {
    printf("Failed to load music: %s\n", filename);
    CloseAudioDevice();
    CloseWindow();
    return 1;
  }

  music.looping = true;
  PlayMusicStream(music);

  SetTargetFPS(60);

  while (!WindowShouldClose()) {
    UpdateMusicStream(music);

    BeginDrawing();
    ClearBackground(ORANGE);

    // Display the filename
    DrawText(filename, 10, 10, 20, WHITE);

    EndDrawing();
  }

	StopMusicStream(music);
  UnloadMusicStream(music);
  CloseAudioDevice();
  CloseWindow();

  return 0;
}
