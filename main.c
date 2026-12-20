/* Soletrando 3D - Etapa 11: quiz nativo PS1 (esqueleto PSn00bSDK)
 * Compilacao e teste real ainda dependem do PSn00bSDK/toolchain MIPS.
 */
#include <psxgpu.h>
#include <psxetc.h>
#include <psxpad.h>
#include <stdint.h>
#include <string.h>

#define MAX_ANSWER 32
static uint8_t pad1[34], pad2[34];
static uint16_t previous;
static const char *words[] = {"IDEIA", "JIBOIA", "MICRO-ONDAS", "AUTOESCOLA", "ANTISSOCIAL", "HEROICO"};
static const char *hints[] = {
 "O ditongo aberto EI perdeu o acento.",
 "O ditongo aberto OI perdeu o acento em paroxitonas.",
 "Usa-se hifen quando o segundo elemento comeca por O.",
 "Sem hifen: prefixo auto + palavra iniciada por vogal diferente.",
 "Sem hifen e com SS para manter o som de S.",
 "O ditongo aberto OI perdeu o acento em paroxitonas."
};
static const char alphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ-";
static int current=0, cursor=0, score=0, state=0, result=0;
static char answer[MAX_ANSWER];
static unsigned int letter=0;

static uint16_t read_buttons(void) {
    if (pad1[0] != 0 || (pad1[1] & 0xF0) != 0x40) return 0;
    return (uint16_t)~(pad1[2] | (pad1[3] << 8));
}
static void clear_answer(void) { memset(answer, 0, sizeof(answer)); cursor=0; }

int main(void) {
    ResetGraph(0);
    InitPAD(pad1, sizeof(pad1), pad2, sizeof(pad2));
    StartPAD();
    ChangeClearPAD(0);
    FntLoad(960, 0);
    FntOpen(16, 16, 288, 208, 0, 512);

    for (;;) {
        uint16_t b=read_buttons();
        uint16_t p=b & (uint16_t)~previous;
        previous=b;

        if (state==0) {
            if (p & PADstart) { state=1; current=0; score=0; clear_answer(); }
        } else if (state==1) {
            if (p & PADleft) letter=(letter+sizeof(alphabet)-2)%(sizeof(alphabet)-1);
            if (p & PADright) letter=(letter+1)%(sizeof(alphabet)-1);
            if ((p & PADcross) && cursor<MAX_ANSWER-1) { answer[cursor++]=alphabet[letter]; answer[cursor]='\0'; }
            if ((p & PADcircle) && cursor>0) { answer[--cursor]='\0'; }
            if (p & PADstart) {
                result=(strcmp(answer, words[current])==0);
                if(result) score+=100;
                state=2;
            }
        } else if (state==2) {
            if (p & PADstart) {
                current++;
                if(current >= (int)(sizeof(words)/sizeof(words[0]))) state=3;
                else { clear_answer(); state=1; }
            }
        } else if (state==3) {
            if (p & PADstart) state=0;
        }

        FntPrint("SOLETRANDO 3D - ETAPA 11\n\n");
        if(state==0) {
            FntPrint("TREINO DE ORTOGRAFIA\n\nSTART: INICIAR\n\nPS1 - PROTOTIPO NATIVO\n");
        } else if(state==1) {
            FntPrint("PALAVRA %d DE 6     PONTOS: %d\n\n",current+1,score);
            FntPrint("Soletrando: %s\n\n",words[current]);
            FntPrint("Sua resposta: %s_\n\n",answer);
            FntPrint("Letra: %c\n",alphabet[letter]);
            FntPrint("ESQUERDA/DIREITA: ESCOLHER LETRA\nX: INSERIR   O: APAGAR\nSTART: CONFERIR\n");
        } else if(state==2) {
            FntPrint("RESPOSTA: %s\n",result?"CORRETA":"NAO FOI DESSA VEZ");
            FntPrint("Grafia esperada: %s\n",words[current]);
            FntPrint("Regra: %s\n\n",hints[current]);
            FntPrint("Pontuacao: %d\nSTART: PROXIMA\n",score);
        } else {
            FntPrint("FIM DO TREINO!\nPONTOS: %d\n\nSTART: MENU\n",score);
        }
        FntFlush(-1);
        VSync(0);
    }
    return 0;
}
