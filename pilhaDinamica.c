#include "pilhaDinamica.h"

#include <stdio.h>

//7 8 9
//4   6
//1 2 3
struct elemento {
  struct peca pc;
  struct elemento *prox;
  int tmh;
};

Pilha * criar() {
  Pilha *pd;
  pd = (Pilha *)malloc(sizeof(Pilha));
  if (pd != NULL) {
    *pd=NULL;
//    (*pd)->pc = NULL;
//    (*pd)->tmh=0;
//    (*pd)->prox=NULL;
  }

  return pd;
}

int inserir(Pilha *pd, struct peca novapecas) {
  if (pd == NULL) {
    return 0;
  } else {
    Elemento *novo = (Elemento *)malloc(sizeof(Elemento));
    if (novo == NULL)
      return 0;
    novo->pc = novapecas;
    novo->prox = *pd;
    if (*pd==NULL){
      novo->tmh=1;
    }else{
      novo->tmh=(*pd)->tmh+1;
    }
    *pd = novo;
    return 1;
  }
}

int vazia(Pilha *pd) {
  if (pd == NULL || *pd == NULL)
    return 1;
  else
    return 0;
}

int remover(Pilha *pd) {
  if (vazia(pd))
    return 0;
  else {
    Elemento *aux = *pd;
    *pd = aux->prox;
    free(aux);
    return 1;
  }
}

int tamanho(Pilha *p){
  if(vazia(p)) return 0;
  return ((*p)->tmh);
}

char letra(Pilha *p){
  if (vazia(p)) return '\0';
  return (*p)->pc.letra;
}

void printaSobrescrito(int tmh) {
    const char *sup[10] = {"⁰", "¹", "²", "³", "⁴", "⁵", "⁶", "⁷", "⁸", "⁹"};

    if (tmh >= 10) {
        printf("%s%s", sup[tmh / 10], sup[tmh % 10]);
    } else {
        printf("%s ", sup[tmh]);
    }
}

void printaPeca(struct peca pc){

  uint8_t r = (pc.cor_hex>> 24) & 0xFF;
  uint8_t g = (pc.cor_hex>> 16) & 0xFF;
  uint8_t b = (pc.cor_hex>> 8)  & 0xFF;

  printf("\033[38;2;%d;%d;%dm [%c] \033[0m",r,g,b,pc.letra);

}

int printaMonteMnr(Pilha p){
  if(p==NULL){
    return 0;
  }

  uint8_t r = (p->pc.cor_hex>> 24) & 0xFF;
  uint8_t g = (p->pc.cor_hex>> 16) & 0xFF;
  uint8_t b = (p->pc.cor_hex>> 8)  & 0xFF;

  printf("\033[38;2;%d;%d;%dm [%c]",r,g,b,p->pc.letra);
  printaSobrescrito(p->tmh);
  printf("\033[0m");
  /*while(p->prox!=NULL){

    uint8_t r = (p->prox->pc.cor_hex>> 24) & 0xFF;
    uint8_t g = (p->prox->pc.cor_hex>> 16) & 0xFF;
    uint8_t b = (p->prox->pc.cor_hex>> 8)  & 0xFF;
    printf("\033[38;2;%d;%d;%dm|\033[0m",r,g,b);
    p=p->prox;
  }*/
  printf(" ");
  return 1;
}

int printaMonte(Pilha * p){
  if(p==NULL || *p==NULL ){
    return 0;
  }
  printaPeca((*p)->pc);
  printf("\n");
  printaMonte(&((*p)->prox));
  return 1;
//  else{
//    Pilha *aux=p;
//    while (aux!=NULL){
//      printaPeca((*aux)->pc);
//      aux=(*aux)->prox;
//    }
//    return 1;
//  }
}

int acessar(Pilha *pd, struct peca *a) {
  if (vazia(pd))
    return 0;
  else {
    *a = (*pd)->pc;
    return 1;
  }
}

int colocaremcima(Pilha *a,Pilha *b){// a em cima de b
  if (a==NULL || b==NULL || *a==NULL || *b==NULL)
    return 0;
  if ((*a)->tmh >= (*b)->tmh){
    Pilha aux=*a;
    while(aux->prox!=NULL){
      aux=aux->prox;
    }
    aux->prox=*b;
    int soma=(*a)->tmh+(*b)->tmh;
    (*a)->tmh=soma;
    *b=*a;
    *a=NULL;
    return 1;
  }
  return 0;
}

void destruir(Pilha *pd) {
  if (pd != NULL) {
    Elemento *aux;
    while (*pd != NULL) {
      aux = *pd;
      *pd = (*pd)->prox;
      free(aux);
    }
    free(pd);
  }
}
