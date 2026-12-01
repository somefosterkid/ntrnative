#include "global.h"

#include "constants/heap.h"
#include "heap.h"
#include "math_util.h"
#include "player_data.h"
#include "pokedex.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "pokemon_types_def.h"
#include "pokewalker.h"
#include "save.h"
#include "save_arrays.h"
#include "trainer_memo.h"
#include "overlay_112_pokewalker_app.h"

// ov112_021EE7A8 (asm-only on DS): PC form only. Stores the Pokewalker's returned mon (or a generated one) into the PC.
#if defined(SDK_PORT) || defined(NONMATCHING)
s32 ov112_021EE8BC(BoxPokemon *boxMon, Pokemon *mon, s32 arg2);
void ov112_021EE970(BoxPokemon *boxMon, s32 arg1);
void ov112_021EE9A4(Pokemon *mon, PlayerProfile *profile, void *arg2, s32 arg3, s32 arg4);
void ov112_021EE7A8(Ov112PokewalkerApp *app);

void ov112_021EE7A8(Ov112PokewalkerApp *app) {
    s32 box;
    s32 slot;
    u16 sp8[2];
    PCStorage *pc;
    BoxPokemon *boxMon;
    Pokemon *mon;
    s32 stored;

    pc = SaveArray_PCStorage_Get(app->saveData);
    mon = AllocMonZeroed(HEAP_ID_154);
    boxMon = Mon_GetBoxMon(mon);
    sub_02032688(app->pokewalker, &sp8[0], &sp8[1]);
    box = sp8[1];
    slot = 0;
    if ((((u32)(app->unk_10E7 << 0x1D)) >> 0x1F) == 0) {
        stored = Pokewalker_TryGetBoxMon(app->pokewalker, boxMon);
        if (stored != 0) {
            app->unk_1F374 = ov112_021EE8BC(boxMon, mon, app->unk_1EC7C);
        }
        ov112_021EE970(boxMon, app->unk_1EC7C);
        app->unk_1EC7C = 0;
        Pokewalker_ClearBoxMon(app->pokewalker);
    } else {
        ov112_021EE9A4(mon, app->profile, &app->unk_9D44, MTRandom() % 24U, 0);
        BoxMonSetTrainerMemo(Mon_GetBoxMon(mon), app->profile, 0, 0xE9, HEAP_ID_154);
        stored = 1;
    }
    if (stored != 0) {
        PCStorage_FindFirstEmptySlot(pc, &box, &slot);
        PCStorage_PlaceMonInBoxByIndexPair(pc, box, slot, boxMon);
        app->unk_1E430 = PCStorage_GetMonByIndexPair(pc, box, slot);
        Pokedex_SetMonSeenFlag(app->pokedex, mon);
        Pokedex_SetMonCaughtFlag(app->pokedex, mon);
    }
    Heap_Free(mon);
}
#endif
