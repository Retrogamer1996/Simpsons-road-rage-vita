#include <psp2/ctrl.h>
#include <psp2/display.h>
#include <psp2/io/fcntl.h>
#include <psp2/io/stat.h>
#include <psp2/kernel/processmgr.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>

struct SaveData {
    uint32_t magic;
    uint32_t total_cash;
    uint32_t unlocked_chars;
    uint32_t unlocked_cars;
};

static bool fileExists(const char* path) {
    SceIoStat st;
    return (sceIoGetstat(path, &st) >= 0);
}

static void autoSave(const SaveData* save) {
    sceIoMkdir("ux0:data/RoadRage", 0777);
    SceUID fd = sceIoOpen("ux0:data/RoadRage/autosave.bin", SCE_O_WRONLY | SCE_O_CREAT | SCE_O_TRUNC, 0777);
    if (fd >= 0) {
        sceIoWrite(fd, save, sizeof(SaveData));
        sceIoClose(fd);
    }
}

static void autoLoad(SaveData* save) {
    memset(save, 0, sizeof(SaveData));
    save->magic = 0x524F4144;
    SceUID fd = sceIoOpen("ux0:data/RoadRage/autosave.bin", SCE_O_RDONLY, 0777);
    if (fd >= 0) {
        sceIoRead(fd, save, sizeof(SaveData));
        sceIoClose(fd);
    }
}

int main(int argc, char* argv[]) {
    (void)argc; (void)argv;
    sceCtrlSetSamplingMode(SCE_CTRL_MODE_ANALOG);

    SaveData save;
    autoLoad(&save);

    bool has_stechng = fileExists("ux0:data/RoadRage/files/stechng.rcf");
    bool has_scrooby = fileExists("ux0:data/RoadRage/files/scrooby.rcf");
    (void)has_stechng;
    (void)has_scrooby;

    SceCtrlData pad;
    while (1) {
        sceCtrlPeekBufferPositive(0, &pad, 1);

        if (pad.buttons & SCE_CTRL_CROSS) {
            save.total_cash += 100;
            autoSave(&save);
            sceKernelDelayThread(150000);
        }

        if ((pad.buttons & SCE_CTRL_START) && (pad.buttons & SCE_CTRL_SELECT)) {
            break;
        }

        sceDisplayWaitVblankStart();
    }

    sceKernelExitProcess(0);
    return 0;
}
