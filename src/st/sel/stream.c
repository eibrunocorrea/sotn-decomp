// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sel.h"

// BSS
static s32 D_801BC300[16]; // unused
static s32 D_801BC340;
static s32 g_StreamDiskIsReady;
static s32 D_801BC348;
static s32 D_801BC34C;

// Check if CD data is ready as long as its not related to reading the position
// of the laser. The status is cached in the `g_StreamDiskIsReady` global.
//
// returns:
//     0 - disk isn't ready for a request
//     1 - disk is ready
s32 StreamDiskIsReady() {
    u8 res;
    int ret;

    // if CD data isn't ready
    if (CdSync(CdlNop, &res) == CdlNoIntr) {
        return g_StreamDiskIsReady = 0;
    }

    ret = CdLastCom();
    if (ret >= CdlGetlocL && ret <= CdlGetlocP || !(res & CdlStatShellOpen)) {
        // clear the command
        CdControlF(CdlNop, NULL);
        return g_StreamDiskIsReady = 0;
    }

    return g_StreamDiskIsReady = 1;
}

u_long* StreamNext(DECENV* dec) {
    u_long* addr;
    StHEADER* sector;
    int* rewindSwitch;
    int count;

    count = 0x40000;
    while (StGetNext(&addr, &sector)) {
        if (--count == 0) {
            dec->isdone = 1;
            return 0;
        }
    }

    rewindSwitch = g_StreamRewindSwitch;
    if (sector->frameCount >= g_StreamEndFrame) {
        *rewindSwitch = 1;
    }

    g_StreamWidth = sector->width;
    g_StreamHeight = sector->height;
    dec->rect[0].w = dec->rect[1].w = count = g_StreamWidth * 3 / 2;
    dec->rect[0].h = dec->rect[1].h = g_StreamHeight;
    dec->slice.h = g_StreamHeight;
    return addr;
}

void StreamNextVlc(DECENV* dec) {
    const int WAIT_TIME = 4;
    int count = WAIT_TIME;
    u_long* next;

    while ((next = StreamNext(dec)) == 0) {
        if (--count == 0)
            return;
    }

    D_801BC340++;
    dec->vlcid = dec->vlcid ? 0 : 1;
    DecDCTvlc(next, dec->vlcbuf[dec->vlcid]);
    StFreeRing(next);
}

void func_801B9924(void) {
    volatile u32 pad[4]; // FAKE
    SetDispMask(0);
    func_801B18F4();
}

void func_801B994C(DECENV* dec, s32 mode) {
    volatile s32 retries = 0x40000;

    while (dec->isdone == 0) {
        if (--retries == 0) {
            dec->isdone = 1;
            dec->rectid = dec->rectid ? 0 : 1;
            dec->slice.x = (s16)(u16)dec->rect[dec->rectid].x;
            dec->slice.y = (s16)(u16)dec->rect[dec->rectid].y;
        }
    }
    dec->isdone = 0;
}

// access to g_StreamIsRGB24 (in the two places it is accessed) is always as an
// array but only the first element is ever read.
extern u32 g_StreamIsRGB24[];

void func_801B99E4(void) {
    RECT rect;

    if (g_StreamDiskIsReady & 1) {
        return;
    }

    if ((*g_StreamIsRGB24 == 1) && D_8003C908) {
        StCdInterrupt();
        D_8003C908 = false;
    }

    rect = g_StreamEnv.dec.slice;
    LoadImage(&g_StreamEnv.dec.slice,
              (u_long*)g_StreamEnv.dec.imgbuf[g_StreamEnv.dec.imgid]);
    g_StreamEnv.dec.imgid = g_StreamEnv.dec.imgid == 0;
    g_StreamEnv.dec.slice.x = g_StreamEnv.dec.slice.x + g_StreamEnv.dec.slice.w;
    if (g_StreamEnv.dec.slice.x <
        g_StreamEnv.dec.rect[g_StreamEnv.dec.rectid].x +
            g_StreamEnv.dec.rect[g_StreamEnv.dec.rectid].w) {
        DecDCTout(g_StreamEnv.dec.imgbuf[g_StreamEnv.dec.imgid],
                  (g_StreamEnv.dec.slice.w * g_StreamEnv.dec.slice.h) / 2);
        return;
    }
    g_StreamEnv.dec.rectid = g_StreamEnv.dec.rectid == 0;
    g_StreamEnv.dec.slice.x = g_StreamEnv.dec.rect[g_StreamEnv.dec.rectid].x;
    g_StreamEnv.dec.slice.y = g_StreamEnv.dec.rect[g_StreamEnv.dec.rectid].y;
    g_StreamEnv.dec.isdone = 1;
}

void func_801B9B7C(DECENV* env, s16 x0, s16 y0, s16 x1, s32 y1) {
    s16 bitsPerPixel;
    s16 width;

    env->vlcbuf[0] = (void*)0x8013C000;
    env->vlcbuf[1] = (void*)0x8015E000;
    env->imgbuf[0] = (u16*)D_801D104C;
    env->vlcid = 0;
    env->imgbuf[1] = (u16*)&D_801D104C[0xb40];
    env->imgid = 0;
    env->rectid = 0;
    env->isdone = 0;

    if (*g_StreamIsRGB24 == 1) {
        width = 480;
        bitsPerPixel = 24;
    } else {
        width = 320;
        bitsPerPixel = 16;
    }

    env->rect[0] = (RECT){
        .x = x0,
        .y = y0,
        .w = width,
        .h = 240,
    };
    env->rect[1] = (RECT){
        .x = x1,
        .y = y1,
        .w = width,
        .h = 240,
    };
    env->slice = (RECT){
        .x = x0,
        .y = y0,
        .w = bitsPerPixel,
        .h = 240,
    };
}

void func_801B9C18(s32 unused, void (*callback)()) {
    const int START_FRAME = 1;

    s32* s0 = g_StreamRewindSwitch;
    DecDCTReset(0);
    *s0 = 0;
    DecDCToutCallback(callback);
    StSetRing((u_long*)(s0 + 2), 40);
    StSetStream(*g_StreamIsRGB24, START_FRAME, -1, NULL, NULL);
}

// the other versions are not confirmed yet
#if VERSION == VER_US || VERSION == VER_BETA_HD
// indices of the variables that follow g_StreamIsRGB24 in memory
enum {
    STREAM_IS_RGB24,
    STREAM_REWIND = 3,
    STREAM_RECT_ID,
};

typedef struct {
    u32 endFrame;
    u32 isRGB24;
    u32 dctMode;
    CdlLOC loc;
} StreamParams;

void PlayMovie(void) {
    u8 result[8];
    StreamInfo* stream;
    s32 skip = 0;
    s16 volume;

    if (g_IsMoviePlaying) {
    restart:
        GsClearVcount();
        stream = g_Streams[g_CurrentStream];
        ((StreamParams*)&g_StreamEndFrame)->endFrame = (s16)stream->frameCount;
        g_StreamIsRGB24[STREAM_IS_RGB24] = (s16)stream->isRGB24;
        D_801BD03C = g_StreamIsRGB24[STREAM_IS_RGB24] | 2;
        func_801B9B7C(&g_StreamEnv.dec, 0, 0, 0, 256);
        CdIntToPos(stream->cdOffset, &((StreamParams*)&g_StreamEndFrame)->loc);
        volume = 0x7F;
        SsSetSerialVol(SS_SERIAL_A, 0x7F, 0x7F);
        SsSetSerialAttr(SS_SERIAL_A, SS_MIX, SS_SON);
        func_801B9924();
        DrawSync(0);
        func_801B9C18(
            (s32) & ((StreamParams*)&g_StreamEndFrame)->loc, func_801B99E4);
        D_801BC340 = 0;
        D_801BC348 = 0;
        CdControlF(CdlSeekL, (u_char*)&((StreamParams*)&g_StreamEndFrame)->loc);
        VSync(0);
        if (!StreamDiskIsReady()) {
        retry:
            while (!CdControl(CdlSetloc, (u_char*)&D_801BD040, NULL)) {
            }
            if (StreamDiskIsReady()) {
                goto stop;
            }
            if (++D_801BC348 > 0x20) {
                g_IsMoviePlaying = 3;
                goto stop;
            }
            if (!CdRead2(CdlModeStream | CdlModeSpeed | CdlModeRT)) {
                goto retry;
            }
            StreamNextVlc(&g_StreamEnv.dec);
            while (1) {
                GsClearVcount();
                DecDCTin(
                    g_StreamEnv.dec.vlcbuf[g_StreamEnv.dec.vlcid], D_801BD03C);
                DecDCTout(
                    g_StreamEnv.dec.imgbuf[g_StreamEnv.dec.imgid],
                    g_StreamEnv.dec.slice.w * g_StreamEnv.dec.slice.h / 2);
                StreamNextVlc(&g_StreamEnv.dec);
                func_801B994C(&g_StreamEnv.dec, 0);
                VSync(0);
                if (skip) {
                    volume -= 0x20;
                    if (volume <= 0) {
                        volume = 0;
                        SsSetSerialVol(SS_SERIAL_A, 0, 0);
                        SsSetSerialAttr(SS_SERIAL_A, SS_MIX, SS_SOFF);
                        g_StreamIsRGB24[STREAM_REWIND] = 1;
                    }
                    SsSetSerialVol(SS_SERIAL_A, volume, volume);
                }
                // no effect, but the code does not match without it
                if (volume <= 0) {
                    stream = NULL;
                }
                g_StreamIsRGB24[STREAM_RECT_ID] =
                    (&g_StreamEnv.dec)->rectid == 0;
                SetDefDispEnv(
                    &g_StreamEnv.disp,
                    g_StreamEnv.dec.rect[g_StreamIsRGB24[STREAM_RECT_ID]].x,
                    g_StreamEnv.dec.rect[g_StreamIsRGB24[STREAM_RECT_ID]].y,
                    g_StreamEnv.dec.rect[g_StreamIsRGB24[STREAM_RECT_ID]].w,
                    g_StreamEnv.dec.rect[g_StreamIsRGB24[STREAM_RECT_ID]].h);
                SetDefDrawEnv(
                    &g_StreamEnv.draw,
                    g_StreamEnv.dec.rect[g_StreamIsRGB24[STREAM_RECT_ID]].x,
                    g_StreamEnv.dec.rect[g_StreamIsRGB24[STREAM_RECT_ID]].y,
                    g_StreamEnv.dec.rect[g_StreamIsRGB24[STREAM_RECT_ID]].w,
                    g_StreamEnv.dec.rect[g_StreamIsRGB24[STREAM_RECT_ID]].h);
                if (g_StreamIsRGB24[STREAM_IS_RGB24] == 1) {
                    do {
                    } while (0);
                    g_StreamEnv.disp.disp.w = g_StreamEnv.disp.disp.w * 2 / 3;
                    g_StreamEnv.disp.isrgb24 = 1;
                }
                PutDispEnv(&g_StreamEnv.disp);
                PutDrawEnv(&g_StreamEnv.draw);
                SetDispMask(1);
                if (StreamDiskIsReady()) {
                    goto stop;
                }
                if (g_StreamIsRGB24[STREAM_REWIND] == 1) {
                    break;
                }
#if VERSION == VER_BETA_HD
                if ((PadRead(1) & PAD_START) && g_GameClearFlag) {
#else
                if (PadRead(1) & (PAD_START | PAD_CROSS)) {
#endif
                    skip = 1;
                }
            }
            g_IsMoviePlaying = 0;
            if (!StreamDiskIsReady()) {
                CdControlF(CdlPause, NULL);
                D_801BC348 = 0;
                DecDCToutCallback(NULL);
                StSetStream(1, -1, -1, NULL, NULL);
                StUnSetRing();
                func_801B18F4();
                DrawSync(0);
                func_801B19F4();
                PutDispEnv(&g_CurrentBuffer->disp);
                PutDrawEnv(&g_CurrentBuffer->draw);
                VSync(0);
                VSync(0);
                return;
            }
            *(u8*)&D_8006C384 = 1;
        }
    stop:
        DecDCToutCallback(NULL);
        StSetStream(1, -1, -1, NULL, NULL);
        StClearRing();
        StUnSetRing();
        D_801BC34C = 0;
        g_StreamEnv.rect.x = 480;
        g_StreamEnv.rect.y = 0;
        g_StreamEnv.rect.w = 480;
        g_StreamEnv.rect.h = 240;
        MoveImage(
            &g_StreamEnv.dec.rect[g_StreamIsRGB24[STREAM_RECT_ID]], 480, 0);
        DrawSync(0);
        if (g_IsMoviePlaying == 3) {
            D_801BC34C = 3;
        }
        while (1) {
            g_StreamEnv.unkFC++;
            switch (D_801BC34C) {
            case 0:
                CdControl(CdlNop, NULL, result);
                if (!(result[0] & CdlStatShellOpen)) {
                    CdControlF(CdlGetTN, NULL);
                    D_801BC34C++;
                }
                break;
            case 1:
                if ((CdSync(1, result) ^ CdlComplete) == 0) {
                    D_801BC34C++;
                }
                if (!(result[0] & CdlStatStandby)) {
                    D_801BC34C = 0;
                }
                if (result[0] & CdlStatShellOpen) {
                    D_801BC34C = 0;
                }
                break;
            case 2:
                CdControl(CdlNop, NULL, result);
                if (result[0] & CdlStatShellOpen) {
                    D_801BC34C = 0;
                }
                break;
            }
            VSync(0);
            if (PadRead(1) & PAD_START) {
                if (D_801BC34C >= 2) {
                    func_801B9924();
                    g_IsMoviePlaying = 1;
                    goto restart;
                }
            }
            g_StreamIsRGB24[STREAM_RECT_ID] =
                (g_StreamIsRGB24[STREAM_RECT_ID] + 1) & 1;
            SetDefDispEnv(
                &g_StreamEnv.disp,
                g_StreamEnv.dec.rect[g_StreamIsRGB24[STREAM_RECT_ID]].x,
                g_StreamEnv.dec.rect[g_StreamIsRGB24[STREAM_RECT_ID]].y,
                g_StreamEnv.dec.rect[g_StreamIsRGB24[STREAM_RECT_ID]].w,
                g_StreamEnv.dec.rect[g_StreamIsRGB24[STREAM_RECT_ID]].h);
            SetDefDrawEnv(
                &g_StreamEnv.draw,
                g_StreamEnv.dec.rect[(g_StreamIsRGB24[STREAM_RECT_ID] + 1) & 1]
                    .x,
                g_StreamEnv.dec.rect[(g_StreamIsRGB24[STREAM_RECT_ID] + 1) & 1]
                    .y,
                g_StreamEnv.dec.rect[(g_StreamIsRGB24[STREAM_RECT_ID] + 1) & 1]
                    .w,
                g_StreamEnv.dec.rect[(g_StreamIsRGB24[STREAM_RECT_ID] + 1) & 1]
                    .h);
            if (g_StreamIsRGB24[STREAM_IS_RGB24] == 1) {
                do {
                } while (0);
                g_StreamEnv.disp.disp.w = g_StreamEnv.disp.disp.w * 2 / 3;
                g_StreamEnv.disp.isrgb24 = 1;
            }
            PutDispEnv(&g_StreamEnv.disp);
            PutDrawEnv(&g_StreamEnv.draw);
            SetDispMask(1);
            MoveImage(
                &g_StreamEnv.rect,
                g_StreamEnv.dec.rect[(g_StreamIsRGB24[STREAM_RECT_ID] + 1) & 1]
                    .x,
                g_StreamEnv.dec.rect[(g_StreamIsRGB24[STREAM_RECT_ID] + 1) & 1]
                    .y);
        }
    }
}
#else
INCLUDE_ASM("st/sel/nonmatchings/stream", PlayMovie);
#endif
