#include <nitro.h>

void *ov05_021F5B74(void *task);
void ResourceHeapItemHeader_Reset(void *item);
void FreeHeapItemData(void *data);

void ov05_021F5A5C(void *task, void *param)
{
    void *item = ov05_021F5B74(task);

    if (item != NULL) {
        ResourceHeapItemHeader_Reset(item);
    }

    FreeHeapItemData(param);
}
