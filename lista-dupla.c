#include <stdio.h>
#include <stdlib.h>

struct produto {
    int codigo;
    int quantidade;
    float valorUnitario;
};

typedef struct produto Produto;

struct elemento {
    Produto produto;
    struct elemento *proximo;
    struct elemento *anterior;
};

typedef struct elemento Elemento;

typedef struct elemento* Lista;

//prototipos
Lista* criarLista();
int inserirInicio(Lista *lista, Produto novoProduto);
void imprimir(Lista *lista);


int main() {

    Produto p1 = {111, 10, 1599.99};
    Produto p2 = {222, 20, 650.33};
    Produto p3 = {333, 15, 199.99};
    Produto p4 = {444, 22, 99.99};

    Lista *lista = criarLista();

    inserirInicio(lista, p1);
    inserirInicio(lista, p2);
    inserirInicio(lista, p3);

    imprimir(lista);

    inserirFim(lista, p4);
    inserirFim(lista, p1);
    imprimir(lista);

    removerInicio(lista);
    removerInicio(lista);
    imprimir(lista);

    removerfim(lista);
    removerfim(lista);
    imprimir(lista);

    return 0;
}


Lista* criarLista() {

    Lista *lista = (Lista*) malloc(sizeof(Lista));

    if(lista != NULL) {
        *lista = NULL; //lista aponta para null = vazia
    }

    return lista;
}

int inserirInicio(Lista *lista, Produto novoProduto) {

    if(lista == NULL) {
        printf("Inserir Inicio: lista null");
        return 0;
    }

    Elemento *elemento = (Elemento*) malloc(sizeof(Elemento));

    if(elemento == NULL) {
        printf("Inserir Inicio: elemento null");
        return 0;
    }

    elemento->produto = novoProduto;
    elemento->proximo = (*lista);
    elemento->anterior = NULL; //primeiro elemento aponta null

    if( *lista != NULL) {
        (*lista)->anterior = elemento;
    }

    *lista = elemento;
    return 1;
}

void imprimir(Lista *lista) {
    if(lista == NULL) {
        printf("Imprimir: lista null");
        return;
    }

    printf("\n--- LISTA DE PRODUTOS ----");

    Elemento *aux = *lista;

    while(aux != NULL) {
        printf("\n%d\t%d\t%.2f", aux->produto.codigo,
                                 aux->produto.quantidade,
                                 aux->produto.valorUnitario);

        aux = aux->proximo;
    }
}


