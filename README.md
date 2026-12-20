# SOLETRANDO 3D — ETAPA 17
## Integração do banco com o fluxo de perguntas

### O que foi acrescentado
- Módulo `game_round.c/.h` que escolhe palavras por dificuldade.
- Controle de rodada, pontuação e sequência de acertos.
- Feedback de resposta correta/incorreta.
- Acesso à explicação da regra após responder.
- Seleção pseudoaleatória sem repetir uma palavra até esgotar o nível.
- Teste de lógica portátil para computador.

### Como integrar no projeto PS1
Adicione `src/word_bank.c` (da etapa 16) e `src/game_round.c` à compilação. Inclua `game_round.h` no código da interface. A interface gráfica deve:
1. Chamar `Round_Start(&state, nivel, seed)`.
2. Mostrar `Round_Current(&state)->hint`.
3. Enviar a resposta para `Round_Submit(&state, resposta)`.
4. Mostrar `Round_Feedback(&state)` e `Round_Explanation(&state)` após a resposta.
5. Chamar `Round_Next(&state)` para a próxima pergunta.

### Teste local
Em computador com GCC:
`gcc -Isrc src/word_bank.c src/game_round.c tests/test_round.c -o test_round`
`./test_round`

O teste local valida a lógica C portátil, não a execução no PlayStation 1.

### Limites
O pacote é código-fonte. Não contém SDK oficial, BIOS, emulador, áudio, FMV ou BIN/CUE. A compilação nativa para PS1 ainda depende de configurar um SDK compatível e testar no emulador/hardware. O conteúdo ortográfico é uma amostra e deve passar por revisão pedagógica.
