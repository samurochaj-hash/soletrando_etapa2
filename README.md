# Soletrando 3D — Etapa 15
## Tela de soletração e teclado virtual (código-fonte experimental para PS1)

Esta etapa acrescenta uma interface de soletração ao protótipo nativo em C.

### O que contém
- Tela de pergunta com palavra-alvo apresentada como pista.
- Teclado gráfico com letras, acentos e hífen.
- Navegação por direcional; X seleciona; O apaga; Start confirma.
- Indicador de progresso e pontuação.
- Uma rodada demonstrativa com a resposta `micro-ondas`.

### Compilação
O `Makefile` é um modelo para um ambiente Psy-Q/libPS compatível. Configure `PSXSDK`, confira os nomes das bibliotecas e adapte as opções à sua instalação. O pacote não inclui SDK, BIOS, emulador nem ferramentas proprietárias.

### Limites
Este é código-fonte experimental, não um executável testado. Ainda é necessário compilar, corrigir eventuais diferenças entre versões do SDK e testar no emulador/hardware. Não gera BIN/CUE por si só. As palavras e regras precisam de revisão editorial antes de uma versão educativa final.
