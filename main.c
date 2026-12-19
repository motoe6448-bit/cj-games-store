// CJ GAMES: loja de Xbox 360 na tela do console. A troca de pagina, B ou Back sai.
#include <stdbool.h>
#include <stdint.h>
#include "xsdk/gpu.h"
#include "xsdk/kernel.h"
#include "xsdk/log.h"
#include "xsdk/present.h"
#include "xsdk/splash.h"
#include "xsdk/text.h"

enum { SPLASH_MS = 1500, BUFFERS = 2, SWAP_INTERVAL = 1, BEGIN_TIMEOUT_MS = 5000, PAGES = 3 };
static const uint32_t BG = 0xFF0A1206;
static const uint32_t GREEN = 0xFF9BF00B;
static const uint32_t WHITE = 0xFFF2F7EC;
static const uint32_t GOLD = 0xFFFFD21A;

static void draw_page(uint32_t page)
{
    xsdk_text_draw(90, 60, 4, GREEN, "CJ GAMES");
    xsdk_text_draw(90, 150, 2, WHITE, "Loja de Xbox 360");
    if (page == 0) {
        xsdk_text_draw(90, 250, 3, WHITE, "593 jogos no catalogo");
        xsdk_text_draw(90, 340, 3, GOLD, "R$ 7 por jogo");
        xsdk_text_draw(90, 420, 2, WHITE, "Monte sua biblioteca com ate 30 jogos");
        xsdk_text_draw(90, 480, 2, WHITE, "30 jogos = R$ 210");
        xsdk_text_draw(90, 540, 2, WHITE, "PES 2027 e FIFA 27: R$ 79,90 cada");
    } else if (page == 1) {
        xsdk_text_draw(90, 250, 3, GREEN, "HD EXTERNO 320GB");
        xsdk_text_draw(90, 340, 3, GOLD, "R$ 220");
        xsdk_text_draw(90, 420, 2, WHITE, "Mais de 30 jogos instalados");
        xsdk_text_draw(90, 480, 2, WHITE, "Desbloqueio Aurora incluso");
        xsdk_text_draw(90, 540, 2, WHITE, "Pronto pra ligar e jogar");
        xsdk_text_draw(90, 600, 2, WHITE, "Entrega gratis em Itajai em 24h");
    } else {
        xsdk_text_draw(90, 250, 3, GREEN, "CJ STREAMING");
        xsdk_text_draw(90, 340, 2, WHITE, "Canais, filmes e series");
        xsdk_text_draw(90, 400, 3, GOLD, "R$ 25,00 por mes");
        xsdk_text_draw(90, 480, 2, WHITE, "Teste gratis de 3 horas");
        xsdk_text_draw(90, 560, 3, WHITE, "WhatsApp (47) 99944-9571");
    }
    xsdk_text_draw(90, 665, 2, GREEN, "A: proxima pagina    B: sair");
}

static void run(uint32_t width, uint32_t height)
{
    uint32_t page = 0;
    uint32_t prev = 0;
    for (;;) {
        INPUT_STATE input = { 0 };
        uint32_t buttons = 0;
        if (XamInputGetState(0, 0, &input) == ERROR_SUCCESS)
            buttons = input.gamepad.buttons;
        if (buttons & (INPUT_GAMEPAD_BACK | INPUT_GAMEPAD_B))
            return;
        if ((buttons & INPUT_GAMEPAD_A) && !(prev & INPUT_GAMEPAD_A))
            page = (page + 1) % PAGES;
        prev = buttons;
        uint32_t address;
        const NTSTATUS status = xsdk_present_begin(&address, BEGIN_TIMEOUT_MS);
        if (!NT_SUCCESS(status)) {
            xsdk_log_write("cjgames: present_begin failed: 0x%08X", (unsigned)status);
            return;
        }
        xsdk_gpu_set_target(width, height);
        draw_page(page);
        xsdk_gpu_resolve(address, width, height, BG);
        xsdk_present_end();
    }
}

int main(void)
{
    xsdk_log_write("cjgames: CJ GAMES store app");
    const NTSTATUS splash = xsdk_splash_show(SPLASH_MS);
    if (!NT_SUCCESS(splash))
        xsdk_log_write("cjgames: splash failed: 0x%08X", (unsigned)splash);
    NTSTATUS status = xsdk_gpu_open();
    if (!NT_SUCCESS(status)) {
        xsdk_log_write("cjgames: gpu_open failed: 0x%08X", (unsigned)status);
        return 1;
    }
    uint32_t width = 0, height = 0;
    status = xsdk_present_open(XSDK_DISPLAY_720P, BUFFERS, SWAP_INTERVAL, &width, &height);
    if (!NT_SUCCESS(status)) {
        xsdk_log_write("cjgames: present_open failed: 0x%08X", (unsigned)status);
        return 1;
    }
    status = xsdk_text_open();
    if (!NT_SUCCESS(status)) {
        xsdk_log_write("cjgames: text_open failed: 0x%08X", (unsigned)status);
        return 1;
    }
    run(width, height);
    xsdk_text_close();
    xsdk_present_close();
    status = xsdk_gpu_close();
    if (!NT_SUCCESS(status))
        xsdk_log_write("cjgames: gpu_close failed: 0x%08X", (unsigned)status);
    xsdk_log_write("cjgames: done");
    return 0;
}
