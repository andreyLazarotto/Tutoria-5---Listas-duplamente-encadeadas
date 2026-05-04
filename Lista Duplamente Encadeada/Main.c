#include <stdio.h>
#include "lista.h"

int main() {
    Lista *l = criar_lista();

    inserir_inicio(l, 20);
    inserir_inicio(l, 10);
    inserir_fim(l, 30);
    inserir_fim(l, 40);

    printf("Inicio -> Fim:\n");
    imprimir_inicio_fim(l);

    printf("Fim -> Inicio:\n");
    imprimir_fim_inicio(l);

    inserir_posicao(l, 25, 2);
    imprimir_inicio_fim(l);

    int removido;
    remover_inicio(l, &removido);
    remover_fim(l, &removido);

    imprimir_inicio_fim(l);

    remover_valor(l, 25);
    imprimir_inicio_fim(l);

    destruir_lista(l);
    return 0;
}