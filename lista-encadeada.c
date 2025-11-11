#include <stdio.h>
#include <stdlib.h>

struct aluno {
    int matricula;
    char nome[50];
    float nota1, nota2, nota3;
};

typedef struct aluno Aluno;

struct elemento {
    Aluno aluno;
    struct elemento *proximo;
};

typedef struct elemento Elemento;

typedef struct elemento* Lista;

//prototipos
Lista* criarLista();
int inserirInicio(Lista *lista, Aluno novoAluno);
void iprimirLista(Lista *lista);
int tamanhoLista(Lista *lista);
int ehListaVazia(Lista *lista);
int removerInicio(Lista *lista);

int main() {

    Aluno a1 = {111, "joao", 1.1, 2.2, 3.3};
    Aluno a2 = {222, "ana", 2.2, 2.2, 3.3};
    Aluno a3 = {333, "maria", 4.1, 7.2, 9.3};

    Lista *lista = criarLista();

    printf("Lista vazia: %d", ehListaVazia(lista));
    inserirInicio(lista, a1);
    inserirInicio(lista, a2);
    inserirInicio(lista, a3);
    
    printf("\n\nLista vazia: %d", ehListaVazia(lista));

    iprimirLista(lista);

    removerInicio(lista);
    removerInicio(lista);

    printf("\n\n Conferir a remocao primeiro");
    iprimirLista(lista);

    printf("\nTamanho lista: %d", tamanhoLista(lista));

    return 0;
}

Lista* criarLista() {

    Lista *lista = (Lista*) malloc(sizeof(Lista));

    //lista != NULL é porque foi possivel alocar memoria
    if(lista != NULL) {
        *lista = NULL; //inicializa a lista 'vazia' 
    }

    return lista;
}

int inserirInicio(Lista *lista, Aluno novoAluno) {

    if(lista == NULL) {
        printf("Inserir Inicio: lista null");
        return 0; //false
    }

    Elemento *novoElemento = (Elemento*) malloc(sizeof(Elemento));

    if(novoElemento == NULL) {
        printf("Inserir Inicio: erro alocar memoria elemento");
        return 0;
    }

    novoElemento->aluno = novoAluno;
    novoElemento->proximo = (*lista);
    *lista = novoElemento;
}

void iprimirLista(Lista *lista) {

    if(lista == NULL) {
        printf("Imprimir: lista null");
        return;
    }

    Elemento *aux = *lista;

    while(aux != NULL) {
        printf("\nMatricula: %d", aux->aluno.matricula);
        printf("\nNome: %s", aux->aluno.nome);
        printf("\nNotas: %.2f  %.2f  %.2f ", aux->aluno.nota1, aux->aluno.nota2, aux->aluno.nota3);
        printf("\n------------------------");

        aux = aux->proximo;
    }
}

int tamanhoLista(Lista *lista) {

    if(lista == NULL) {
        printf("tamanho lista: nulla");
        return 0;
    }

    Elemento *aux = *lista;
    int cont = 0;

    while(aux != NULL) {
        cont++;
        aux = aux->proximo;
    }

    return cont;
}

int ehListaVazia(Lista *lista) {

    if(lista == NULL) {
        return 1;
    }

    if(*lista == NULL) {
        return 1;
    }

    return 0;
}

int removerInicio(Lista *lista) {

    if(ehListaVazia(lista)) {
        printf("Remover Inicio: lista vazia");
        return 0;
    }

    //memoria o endereco do primeiro elemento
    Elemento *atual = *lista;
    *lista = atual->proximo;

    //libera memoria do elemento removido
    free(atual);

    return 1;
}