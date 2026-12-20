# SOLETRANDO 3D — ETAPA 16
## Banco de palavras e regras ortográficas

Esta etapa adiciona um módulo independente de conteúdo educativo em C para ser integrado à interface do projeto PS1.

### Incluído
- 20 palavras e expressões de demonstração.
- Forma atual, forma anterior quando aplicável, categoria e explicação curta.
- Funções para contar itens, obter uma palavra e conferir uma resposta.
- Níveis de dificuldade indicativos.

### Exemplos do banco
- ideia (antes: idéia)
- heroico (antes: heróico)
- voo (antes: vôo)
- enjoo (antes: enjôo)
- paraquedas (antes: pára-quedas)
- micro-ondas (o hífen permanece)
- autoescola (sem hífen)
- antissocial (sem hífen; dobra-se o s)
- anti-inflamatório (hífen mantido)
- pôde (acento diferencial mantido para distinguir de pode)

### Integração
Inclua `src/word_bank.c` no projeto e use `word_bank.h`. A função `WordBank_CheckAnswer` compara a resposta com a grafia cadastrada, ignorando diferenças entre maiúsculas e minúsculas apenas para letras ASCII. Acentos devem ser digitados corretamente. Para o PS1, será necessário escolher uma codificação e uma fonte que exibam os caracteres acentuados corretamente.

### Limites e validação
O banco é uma amostra inicial, não uma cobertura completa do Acordo Ortográfico. As explicações são resumos didáticos e devem passar por revisão pedagógica antes de uma publicação. Este pacote contém código-fonte, não um executável compilado. Não inclui SDK, BIOS, emulador, áudio, FMV ou imagem BIN/CUE.
