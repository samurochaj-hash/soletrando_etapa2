#include "word_bank.h"
#include <stddef.h>
#include <string.h>
#include <ctype.h>

static const WordEntry words[] = {
    {"ideia", "idéia", "Substantivo: pensamento ou conceito.", "Ditongos abertos ei e oi em palavras paroxítonas perderam o acento.", 1},
    {"heroico", "heróico", "Adjetivo: relativo a herói.", "Ditongos abertos ei e oi em palavras paroxítonas perderam o acento.", 1},
    {"voo", "vôo", "Substantivo: ato de voar.", "Sequências oo e ee deixaram de receber acento circunflexo.", 1},
    {"enjoo", "enjôo", "Substantivo: sensação de náusea.", "Sequências oo e ee deixaram de receber acento circunflexo.", 1},
    {"paraquedas", "pára-quedas", "Equipamento usado para descer lentamente no ar.", "A palavra passou a ser escrita sem hífen.", 2},
    {"micro-ondas", "micro-ondas", "Aparelho usado para aquecer alimentos.", "Mantém-se o hífen quando o prefixo termina com a mesma vogal que inicia o segundo elemento.", 2},
    {"autoescola", "auto-escola", "Escola de formação de condutores.", "Em geral, não se usa hífen quando o prefixo termina em vogal diferente da que inicia o segundo elemento.", 2},
    {"antissocial", "anti-social", "Que contraria a convivência social.", "Sem hífen diante de s; a consoante s é duplicada.", 2},
    {"anti-inflamatório", "anti-inflamatório", "Medicamento ou substância contra inflamação.", "Usa-se hífen quando o prefixo termina e o segundo elemento começa com a mesma vogal.", 3},
    {"contra-ataque", "contra-ataque", "Ação de responder a um ataque.", "Usa-se hífen quando o prefixo termina e o segundo elemento começa com a mesma vogal.", 3},
    {"bem-vindo", "bem-vindo", "Expressão de acolhimento.", "A palavra bem-vindo mantém o hífen.", 1},
    {"recém-nascido", "recém-nascido", "Bebê que acabou de nascer.", "O elemento recém- é ligado por hífen.", 2},
    {"guarda-chuva", "guarda-chuva", "Objeto usado para proteção contra chuva.", "Compostos consagrados mantêm o hífen.", 1},
    {"coautor", "co-autor", "Pessoa que escreve ou realiza algo com outra.", "Em geral, o prefixo co- se aglutina ao segundo elemento.", 2},
    {"infraestrutura", "infra-estrutura", "Conjunto de instalações e serviços básicos.", "Em geral, não se usa hífen quando o prefixo termina em vogal e o segundo elemento começa por vogal diferente.", 2},
    {"pôde", "pôde", "Forma do verbo poder no passado.", "O acento diferencial permanece para distinguir pôde (passado) de pode (presente).", 2},
    {"pode", "pode", "Forma do verbo poder no presente.", "Não recebe acento; distingue-se de pôde pelo tempo verbal.", 1},
    {"têm", "têm", "Forma plural do verbo ter.", "O acento diferencial de número permanece: ele tem / eles têm.", 2},
    {"vem", "vem", "Forma singular do verbo vir.", "No plural, escreve-se vêm: ele vem / eles vêm.", 2},
    {"linguiça", "lingüiça", "Alimento feito de carne temperada.", "O trema foi abolido em palavras portuguesas; a pronúncia usual é mantida.", 1}
};

static int ascii_case_equal(const char *a, const char *b) {
    unsigned char ca, cb;
    if (!a || !b) return 0;
    while (*a && *b) {
        ca = (unsigned char)*a++;
        cb = (unsigned char)*b++;
        if (ca < 128 && cb < 128) {
            if (tolower(ca) != tolower(cb)) return 0;
        } else if (ca != cb) {
            return 0;
        }
    }
    return *a == '\0' && *b == '\0';
}

int WordBank_Count(void) {
    return (int)(sizeof(words) / sizeof(words[0]));
}

const WordEntry *WordBank_Get(int index) {
    if (index < 0 || index >= WordBank_Count()) return NULL;
    return &words[index];
}

int WordBank_CheckAnswer(int index, const char *typed) {
    const WordEntry *entry = WordBank_Get(index);
    if (!entry || !typed) return 0;
    return ascii_case_equal(entry->answer, typed);
}
