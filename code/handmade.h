#if !defined(HANDMADE_H)

/*
  HANDMADE_INTERNAL:
    0 - Build for public release
    1 - Build for developer only

  HANDMADE_SLOW:
    0 - No slow code allowed
    1 - Slow code welcome
*/

#if HANDMADE_SLOW
#define Assert(Expression) if(!(Expression)) {*(int *)0 = 0;}
#else
#define Assert(Expression)
#endif

#define Kilobytes(Value) ((Value) * 1024LL)
#define Megabytes(Value) (Kilobytes(Value) * 1024LL)
#define Gigabytes(Value) (Megabytes(Value) * 1024LL)
#define Terabytes(Value) (Gigabytes(Value) * 1024LL)

#define ArrayCount(Array) (sizeof(Array) / sizeof((Array)[0]))

inline uint32
SafeTruncateUInt64(uint64 Value)
{
    // TODO: add defines for maximum value
    Assert(Value <= 0xFFFFFFFF);
    uint32 Result = (uint32)Value;
    return(Result);
}

/*
  services that the platform layer provides to the game
*/
#if HANDMADE_INTERNAL
/* IMPORTANT

   These are NOT for doing anything in the shipping game -
   they are blocking and the write doesn't protect against lost data!
 */
typedef struct debug_read_file_result
{
    uint32 ContentsSize;
    void *Contents;
} debug_read_file_result;

internal debug_read_file_result DebugPlatformReadEntireFile(char *Filename);
internal void DebugPlatformFreeFileMemory(void *Memory);
internal bool32 DebugPlatformWriteEntireFile(char *Filename, uint32 MemorySize, void *Memory);
#endif

/*
  services that the game provides to the platform layer
  (this may expand in the future - sound on a separate thread, etc.)
*/

/*
  takes four things

  - timing
  - controller / keyboard input
  - bitmap buffer to use
  - sound buffer to use
*/
// todo: in the future, rendering _specifically_ will become a three-tiered abstraction
typedef struct game_offscreen_buffer
{
    // pixels are always 32-bits wide, memory order BB GG RR XX
    void *Memory;
    int Width;
    int Height;
    int Pitch;
} game_offscreen_buffer;

typedef struct game_sound_output_buffer
{
    int SamplesPerSecond;
    int SampleCount;
    int16 *Samples;
} game_sound_output_buffer;

typedef struct game_button_state
{
    int HalfTransitionCount;
    bool32 EndedDown;
} game_button_state;

typedef struct game_controller_input
{
    bool32 IsAnalog;

    real32 StartX;
    real32 StartY;

    real32 MinX;
    real32 MinY;

    real32 MaxX;
    real32 MaxY;

    real32 EndX;
    real32 EndY;

    union
    {
        game_button_state Buttons[6];
        struct
        {
            game_button_state Up;
            game_button_state Down;
            game_button_state Left;
            game_button_state Right;
            game_button_state LeftShoulder;
            game_button_state RightShoulder;
        };
    };
} game_controller_input;

typedef struct game_input
{
    // TODO: insert clock values here
    game_controller_input Controllers[4];
} game_input;

typedef struct game_memory
{
    bool32 IsInitialized;

    uint64 PermanentStorageSize;
    void *PermanentStorage; // required to be cleared to zero at startup

    uint64 TransientStorageSize;
    void *TransientStorage; // required to be cleared to zero at startup
} game_memory;

typedef struct game_state
{
    int ToneHz;
    int GreenOffset;
    int BlueOffset;
} game_state;

internal void
GameUpdateAndRender(
    game_memory *Memory,
    game_input *Input,
    game_offscreen_buffer *Buffer,
    game_sound_output_buffer *SoundBuffer);

#define HANDMADE_H
#endif