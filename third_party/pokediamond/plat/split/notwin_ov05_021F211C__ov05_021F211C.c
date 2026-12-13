#include <nitro.h>

void *ov05_021F2F3C(void *mapObj);
BOOL ov05_021F2460(void *param0, int param1);
void *ov05_021F1FE0(void *mapObj, int param1);
void ov05_021F32BC(void *param0, void *mapObj, void **param2, int param3);

void ov05_021F211C(void *mapObj, void **billboard, int param2)
{
    void *v0 = ov05_021F2F3C(mapObj);

    if (ov05_021F2460(v0, param2) == FALSE) {
        *billboard = ov05_021F1FE0(mapObj, param2);
    } else {
        ov05_021F32BC(v0, mapObj, billboard, param2);
    }
}
