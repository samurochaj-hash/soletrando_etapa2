#include "quiz.h"
#include <string.h>
const Palavra palavras[] = {
{"ideia", "Concepcao ou pensamento.", "Ditongos abertos em paroxitonas perderam o acento."},
{"jiboia", "Uma especie de serpente.", "Ditongo aberto em paroxitona sem acento."},
{"heroico", "Digno de um heroi.", "Ditongo aberto em paroxitona sem acento."},
{"voo", "Deslocamento pelo ar.", "O encontro oo nao recebe mais circunflexo."},
{"leem", "Eles fazem a leitura.", "O encontro ee nao recebe mais circunflexo."},
{"creem", "Eles acreditam.", "O plural de crer perdeu o circunflexo."},
{"pode", "Ele consegue, no presente.", "Pode no presente nao tem acento."},
{"pôde", "Ele conseguiu, no passado.", "O acento diferencial distingue pode de pôde."},
{"pôr", "Verbo que significa colocar.", "O verbo pôr conserva o acento diferencial."},
{"saída", "Ato de sair.", "O i tonico em hiato permanece acentuado neste caso."},
{"micro-ondas", "Aparelho para aquecer alimentos.", "Vogais iguais na fronteira do prefixo exigem hifen neste caso."},
{"autoescola", "Estabelecimento para aprender a dirigir.", "Vogais diferentes: sem hifen neste caso."},
{"antissocial", "Que evita a convivencia social.", "Antes de s, sem hifen, duplica-se o s."},
{"anti-inflamatório", "Que combate inflamacoes.", "Vogais iguais: usa-se hifen neste caso."},
{"ex-aluno", "Pessoa que foi aluno anteriormente.", "O prefixo ex- com sentido de anterioridade usa hifen."},
{"bem-estar", "Estado de satisfacao e conforto.", "A palavra composta bem-estar usa hifen."}
};
const size_t total_palavras = sizeof palavras / sizeof palavras[0];
int resposta_correta(size_t i, const char *r) {
 return i < total_palavras && r && strcmp(palavras[i].palavra,r)==0;
}
