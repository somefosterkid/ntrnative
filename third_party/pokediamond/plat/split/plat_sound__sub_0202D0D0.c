#include "sound.h"

#include <nitro.h>
#include <string.h>

#include "constants/species.h"

#include "global/utility.h"

#include "communication_system.h"
#include "heap.h"
#include "sound_playback.h"
#include "sound_system.h"

#define BGM_PLAYER_NORMAL_CHANNELS 0x7FF
#define BGM_PLAYER_EXTRA_CHANNELS  0x7FFF

#define WAVEFORM_SAMPLE_WINDOW 100 // Used to generate amplitude graphs from waveform data
#define WAVEFORM_MAX_AMPLITUDE 9

static void Sound_LoadSoundEffectsForSceneWithState(u8 scene);
static void Sound_Impl_PlayFieldBGM(u16 bgmID, int unused);
static void Sound_Impl_ResumeAndSwitchFieldBGM(u16 bgmID, u16 unused);
static void Sound_Impl_PlayBattleBGM(u16 bgmID, int unused);
static void sub_020048AC(u16 bgmID, int unused);
static void Sound_Impl_PlayContestBGM(u16 bgmID, int unused);
static void sub_020048F0(u16 bgmID, int unused);
static void Sound_Impl_LoadSubSceneSoundData(u8 scene);
static void Sound_Impl_PlayCutsceneBGM(u8 scene, u16 bgmID, int unused);
static void Sound_Impl_ReverseBuffer(u8 *buffer, u32 size);
static void Sound_Impl_FadeToBGM(u8 unused1, u16 bgmID, int fadeOutFrames, int fadeInFrames, u8 bankState, void *unused2);
static void Sound_SetBGMAllocatableChannels(u16 channels);
static void Sound_Impl_PauseOrStopFieldBGM(void);
static void Sound_Impl_FilterCallback(void *bufferL, void *bufferR, u32 length, NNSSndCaptureFormat format, void *arg);
static const SNDWaveData *Sound_Impl_GetWaveDataForSpecies(int species);

static s8 sWaveBuffer[SOUND_WAVE_BUFFER_SIZE] ATTRIBUTE_ALIGN(32);
#if defined(SDK_PORT) || defined(NONMATCHING)
extern int sPlaybackMode __asm__("dp_plat_sound_sPlaybackMode");
#else
extern int sPlaybackMode;
#endif

void Sound_SetBGMFixed(u8 fixed);

u8 Sound_IsBGMFixed(void);

void Sound_SetCurrentBGM(u16 bgmID);

u16 Sound_Impl_GetCurrentBGM(void);

void Sound_SetNextBGM(u16 bgmID);

u16 Sound_GetNextBGM(void);

void Sound_SetFieldBGM(u16 bgmID);

void Sound_SetScene(u8 scene);

void Sound_SetSubScene(u8 scene);

int Sound_LoadSoundEffectsForScene(u8 scene);

BOOL Sound_SetSceneAndPlayBGM(u8 scene, u16 bgmID, int unused);

void Sound_LoadSoundEffectsForSceneWithState(u8 scene);

void Sound_Impl_PlayFieldBGM(u16 bgmID, int unused);

void Sound_Impl_ResumeAndSwitchFieldBGM(u16 bgmID, u16 unused);

void Sound_LoadSoundDataForFieldBGM(u16 seqID, u16 currentBankID);

void Sound_Impl_PlayBattleBGM(u16 bgmID, int unused);

void sub_020048AC(u16 param0, int param1);

void Sound_Impl_PlayContestBGM(u16 bgmID, int unused);

void sub_020048F0(u16 bgmID, int unused);

void Sound_Impl_LoadSubSceneSoundData(u8 scene);

void Sound_Impl_PlayCutsceneBGM(u8 scene, u16 bgmID, int unused);

void Sound_SwapBGM(u16 bgmID);

void Sound_LoadHeapStateBGM(void);

int Sound_GetHeapState(enum SoundHeapState state);

void Sound_SetBGMPlayerPaused(u8 playerID, BOOL paused);

void Sound_ClearBGMPauseFlags(void);

void Sound_FadeVolumeForHandle(enum SoundHandleType handleType, int targetVolume, int frames);

void Sound_SetInitialVolumeForHandle(enum SoundHandleType handleType, int volume);

void Sound_AdjustVolumeForVoiceChat(int seqID);

void Sound_AdjustVolumeForVoiceChatEx(int seqID, enum SoundHandleType handleType);

void Sound_SetInitialVolumeForSequence(u16 seqID, int volume);

BOOL Sound_PlaySequenceWithPlayer(enum SoundHandleType handleType, int playerID, u16 seqID);

int Sound_GetNumberOfPlayingSequencesForPlayer(int playerID);

u8 Sound_GetPlayerForSequence(u16 seqID);

int Sound_GetSequenceIDFromSoundHandle(NNSSndHandle *handle);

const NNSSndArcBankInfo *Sound_GetBankInfoForSequence(int seqID);

u16 Sound_GetBankIDFromSequenceID(int seqID);

MICResult Sound_StartMicAutoSampling(MICAutoParam *param);

MICResult Sound_StopMicAutoSampling(void);

MICResult Sound_StartMicManualSampling(MICSamplingType type, void *buffer, MICCallback callback, void *param)
{
    return MIC_DoSamplingAsync(type, buffer, callback, param);
}

NNSSndWaveOutHandle *Sound_GetWaveOutHandle(enum WaveOutChannel channel);

BOOL Sound_AllocateWaveOutChannel(enum WaveOutChannel channel);

void Sound_FreeWaveOutChannel(enum WaveOutChannel channel);

BOOL Sound_PlayWaveOut(WaveOutParam *param, enum WaveOutChannel channel);

void Sound_StopWaveOut(enum WaveOutChannel channel);

BOOL Sound_IsWaveOutPlaying(enum WaveOutChannel channel);

void Sound_SetWaveOutPan(enum WaveOutChannel channel, u8 pan);

void Sound_SetWaveOutSpeed(enum WaveOutChannel channel, u32 speed);

void Sound_SetWaveOutVolume(enum WaveOutChannel channel, int volume);

BOOL Sound_PlayWaveOutReversed(u16 waveArcID, int volume, int pan, enum WaveOutChannel channel, enum HeapID heapID);

void Sound_Impl_ReverseBuffer(u8 *buffer, u32 size);

void Sound_StopWaveOutReversed(enum WaveOutChannel channel);

BOOL Sound_IsCaptureActive(void);

BOOL Sound_StartReverb(int volume);

void Sound_StopReverb(int frames);

void Sound_SetReverbVolume(int targetVolume, int frames);

BOOL Sound_StartFilter(void);

void Sound_StopFilter(void);

void Sound_SetFilterSize(int size);

void Sound_SetPitchForHandle(enum SoundHandleType handleType, u16 tracks, int pitch);

void Sound_SetPitchForSequence(u16 seqID, u16 tracks, int pitch);

void Sound_SetPanForHandle(enum SoundHandleType handleType, u16 tracks, int pan);

void Sound_SetTempoRatioForHandle(enum SoundHandleType handleType, int tempoRatio);

void Sound_SetPlaybackMode(int mode);

void Sound_SetFadeCounter(int frames);

void Sound_SetFollowUpWaitFrames(int frames);

BOOL Sound_UpdateFollowUpWaitFrames();

void Sound_SetMasterVolume(int volume);

void *Sound_GetWaveBuffer(void);

// Needs to be set to FIELD_BGM_BANK_STATE_SWITCH before calling
// Sound_PlayBGM, if the bank needs to be switched
void Sound_SetFieldBGMBankState(int state);

BOOL Sound_FadeOutAndPlayBGM(u8 unused1, u16 bgmID, int fadeOutFrames, int waitFrames, u8 bankState, void *unused2);

BOOL Sound_FadeToBGM(u8 unused1, u16 bgmID, int fadeOutFrames, int waitFrames, int fadeInFrames, u8 bankState, void *unused2);

void Sound_Impl_FadeToBGM(u8 unused1, u16 bgmID, int fadeOutFrames, int fadeInFrames, u8 bankState, void *unused2);

const u8 *Sound_WaveData_GetSamples(const SNDWaveData *data);

const u32 Sound_WaveData_GetLoopLength(const SNDWaveData *data);

const SNDWaveData *Sound_LoadPokedexDataForSpecies(int species);

const SNDWaveData *Sound_Impl_GetWaveDataForSpecies(int species);

u32 Sound_GetNumberOfPlayedCrySamples(int unused, const SNDWaveData *data, int pitch);

u32 Sound_GetTicksForHandle(enum SoundHandleType handleType);

// Maps the number of times the sample midpoint (128) is crossed in a certain window
// (the values) to an amplitude from 0-8 (the indices)
extern const u8 sCrossingsToAmplitudeMapping[WAVEFORM_MAX_AMPLITUDE];

// Stores the most frequent amplitude levels of the given waveform data
// within the last WAVEFORM_SAMPLE_WINDOW samples in `amplitudes`
// Used exclusively to generate the bar graphs for pokemon cries in the pokedex
void Sound_WaveData_AccumulateAmplitudes(const SNDWaveData *data, u8 *amplitudes, int numAmplitudes, int pitch);

void Sound_Impl_FilterCallback(void *bufferL, void *bufferR, u32 length, NNSSndCaptureFormat format, void *arg);

void Sound_SetBGMAllocatableChannels(u16 channels);

void Sound_ConfigureBGMChannelsAndReverb(enum SoundChannelConfig config);

void Sound_Impl_PauseOrStopFieldBGM(void);

void Sound_SetPlayerVolume(int playerID, int volume);

void Sound_Set2PokemonCriesAllowed(BOOL allowed);

void sub_02005464(BOOL param0);
