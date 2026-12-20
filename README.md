# Soletrando 3D — Etapa 14
## Integração do palco, apresentador e participantes (base experimental PS1)

Este pacote reúne uma cena de demonstração em C para um projeto PlayStation 1 baseado em Psy-Q/libPS.

### Conteúdo
- `src/main.c`: loop principal, cena e transição de entrada.
- `src/scene.c` / `src/scene.h`: palco, púlpitos e personagens estilizados desenhados com primitivas poligonais.
- `src/input.c` / `src/input.h`: leitura básica do controle digital.
- `Makefile`: modelo de compilação; ajuste `PSXSDK` e as ferramentas para o ambiente instalado.

### Controles previstos
- Direcional: mover a seleção.
- X: confirmar.
- Triângulo: avançar a demonstração.
- Start: reiniciar a cena.

### Compilação
Este pacote é código-fonte de referência. Ele **não inclui** Psy-Q, BIOS, emulador ou ferramentas proprietárias.
Configure o caminho do SDK e adapte o Makefile à sua instalação. O código ainda precisa ser compilado e testado no SDK/emulador antes de ser considerado funcional no hardware.

### Limites desta etapa
Os personagens são representações poligonais simples, não modelos articulados completos. Não há vozes, músicas, FMV ou imagem BIN/CUE nesta etapa. Use apenas áudio e vídeo próprios ou devidamente licenciados.
