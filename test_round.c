#include <assert.h>
#include <stdio.h>
#include "game_round.h"

int main(void) {
    RoundState game;
    const WordEntry *entry;
    Round_Start(&game, 1, 12345u);
    assert(game.count > 0);
    entry = Round_Current(&game);
    assert(entry != 0);
    assert(Round_Submit(&game, entry->answer) == 1);
    assert(game.score == 100);
    assert(Round_Explanation(&game)[0] != '\0');
    Round_Next(&game);
    assert(game.position == 1);
    assert(Round_Submit(&game, "resposta-errada") == 0);
    assert(game.streak == 0);
    puts("Testes do fluxo de rodada: OK");
    return 0;
}
