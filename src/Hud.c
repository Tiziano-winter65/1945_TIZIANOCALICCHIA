#include "Hud.h"

#define HUD_SCALE 1.2f      // ingrandimento (lo sprite originale è piccolo)
#define HUD_MARGIN 10.0f    // distanza dal bordo dello schermo
#define DIGITS_SHOWN 6      // cifre mostrate: 000000
#define DIGIT_Y 107
#define DIGIT_H 13
#define DIGIT_CELL 11  
//BARRA VITA//
#define BAR_SCALE 2.0f
#define BAR_BORDER 2        // spessore della cornice nell'atlas, in pixel
#define ICON_SCALE 1.0f    

static const Rectangle labelSource = {575, 161, 58, 13};    
static const Rectangle barSource  = {372, 211, 130, 14};   // cornice della barra
static const Rectangle iconSource = {137, 206, 29, 22};    // aereo piccolo


static const int digitX[10] = {580, 593, 601, 611, 621, 632, 642, 653, 662, 672};
static const int digitW[10] = { 10,   5,   9,   9,   9,   9,   9,   8,  10,  10};

void DrawHud(int score, const Player *player, Texture2D atlas)
{
    if (score < 0) score = 0;
    if (score > 999999) score = 999999;

    BeginBlendMode(BLEND_ADDITIVE);   

    // Scritta "SCORE:"
    Rectangle labelDest = {
        HUD_MARGIN, HUD_MARGIN,
        labelSource.width * HUD_SCALE, labelSource.height * HUD_SCALE
    };
    DrawTexturePro(atlas, labelSource, labelDest, (Vector2){0, 0}, 0.0f, WHITE);

    float x = HUD_MARGIN + labelDest.width + 8.0f;

    // Divisore per prendere la cifra più a sinistra: 100000 per 6 cifre
    int divisor = 1;
    for (int i = 1; i < DIGITS_SHOWN; i++) divisor *= 10;

    for (int i = 0; i < DIGITS_SHOWN; i++)
    {
        int d = (score / divisor) % 10;     // cifra da disegnare
        divisor /= 10;

        Rectangle source = { digitX[d], DIGIT_Y, digitW[d], DIGIT_H };

       
        float offset = (DIGIT_CELL - digitW[d]) / 2.0f * HUD_SCALE;

        Rectangle dest = {
            x + offset, HUD_MARGIN,
            digitW[d] * HUD_SCALE, DIGIT_H * HUD_SCALE
        };
        DrawTexturePro(atlas, source, dest, (Vector2){0, 0}, 0.0f, WHITE);

        x += DIGIT_CELL * HUD_SCALE;
    }

    EndBlendMode();
    
    float barW = barSource.width * BAR_SCALE;
    float barH = barSource.height * BAR_SCALE;
    float barX = HUD_MARGIN;
    float barY = GetScreenHeight() - HUD_MARGIN - barH;

    DrawTexturePro(atlas, barSource, (Rectangle){ barX, barY, barW, barH },
                   (Vector2){0, 0}, 0.0f, WHITE);

    // Riempimento verde dentro la cornice
    float border = BAR_BORDER * BAR_SCALE;
    float ratio = (float)(PLAYER_MAX_HITS - player->hits) / PLAYER_MAX_HITS;
    if (player->lives <= 0) ratio = 0.0f;

    DrawRectangleRec((Rectangle){
        barX + border,
        barY + border,
        (barW - border * 2) * ratio,
        barH - border * 2
    }, GREEN);

    // Icone delle vite, sopra la barra
    float iconW = iconSource.width * ICON_SCALE;
    float iconH = iconSource.height * ICON_SCALE;
    float iconY = barY - 6.0f - iconH;

    for (int i = 0; i < player->lives; i++)
    {
        Rectangle dest = { HUD_MARGIN + i * (iconW + 6.0f), iconY, iconW, iconH };
        DrawTexturePro(atlas, iconSource, dest, (Vector2){0, 0}, 0.0f, WHITE);
    }
}