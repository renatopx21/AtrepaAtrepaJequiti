#include "funcoes.h"

Par comer(Pilha***matriz,Par s,char p,int n){
  Par dst;
  int sentido;
  int primeiraexec=1;
  do{
    dst=s;
    if(!primeiraexec){
      printf("\nLocalização inválida tente novamente: ");
    }else{
      printf("\nDigite a pilha que vai comer(com base no numpad): ");
    }
    if (scanf("%d", &sentido) != 1) {
      while (getchar() != '\n');
        sentido = 0;
    }
    switch (sentido){
      case 1:
        dst.x++;dst.y--;break;
      case 2:
        dst.x++;break;
      case 3:
        dst.x++;dst.y++;break;


      case 4:
        dst.y--;break;
      case 6:
        dst.y++;break;


      case 7:
        dst.x--;dst.y--;break;
      case 8:
        dst.x--;break;
      case 9:
        dst.x--;dst.y++;break;

      default:
        break;
    }
    primeiraexec=0;
  }
  while (dst.x<0 || dst.x>=n || dst.y<0 || dst.y>=n ||(*matriz[dst.x][dst.y])==NULL || (dst.x==s.x && dst.y==s.y)||(!colocaremcima(matriz[s.x][s.y],matriz[dst.x][dst.y])));
  return dst;
};

int isolado(Pilha*** matriz,Par s,int n){
  int dx[] = {-1, 0, 1, -1, 1, -1, 0, 1};
  int dy[] = {-1, -1, -1, 0, 0, 1, 1, 1};
  Par dst;

  for (int w = 0; w < 8; w++) {
    dst.x = s.x+dx[w];
    dst.y = s.y+dy[w];
    if (dst.x < 0 || dst.y < 0 || dst.x >= n || dst.y >= n)
      continue;
    else if (*matriz[dst.x][dst.y] == NULL || tamanho(matriz[dst.x][dst.y])>tamanho(matriz[s.x][s.y]))
      continue;// ideia de jp
    return 0;
    }
  return 1;
}

int aindaJg(Pilha***matriz,char p,int n){
  Par atual;
  for (int i=0;i<n;i++){
    for(int j=0;j<n;j++){
      atual.x=i;
      atual.y=j;
      if (*matriz[i][j]!=NULL && (letra(matriz[i][j])==p && ! isolado(matriz,atual,n))) return 1;
    }
  }
  return 0;
}

void resultadoFinal(Pilha** jnt4,int n,int maior, int *qtds){
  for (int k=maior;k>0;k--){
    for(int i=0;i<4;i++){
      if (k==qtds[i]){
        struct peca pc;
        acessar(jnt4[i],&pc);
        printaPeca(pc);
        qtds[i]--;
        remover(jnt4[i]);
      }
      else if (qtds[i]<k){
            printf(" [/] ");
      }
    }
    printf("\n");
  }
  printf("\n [A]  [B]  [C]  [D] ");
}

Par selecionar(Pilha*** matriz,char p,int n){
  Par s;
  int primeiraexec=1;
  do{
    if(!primeiraexec ){
      printf("\nLocalização inválida tente novamente: ");
    }else{
      printf("\nDigite a linha(1-%d) e a coluna(a-%c) da pilha que deseja selecionar: ",n,96+n);
    }
    char c;
    if (scanf("%d %c", &s.x, &c) != 2) {
      while (getchar() != '\n');
      s.x = -1;
    } else {
      s.x--;
      s.y = c - 'a';
    }
    primeiraexec=0;
  }
  while (s.x<0 || s.x>=n || s.y<0 || s.y>=n || *matriz[s.x][s.y]==NULL || letra(matriz[s.x][s.y])!=p || isolado(matriz,s,n));
  return s;

}
/*
int Ta(Par *prs,Par s,int pos){
  for (int i=0;i<pos;i++){
    if (prs[i].x==s.x && prs[i].y==s.y)
      return 1;
  }
  return 0;
}
*/
void printaMatriz(Pilha***matriz,int n){
  for(int i=0;i<n;i++){
    for(int j=0;j<n;j++){
      if((*matriz[i][j])==NULL)
        printf(" [ ]   ");
      else{
        printaMonteMnr(*matriz[i][j]);
      }
    }
    printf("\t[%d] \n",i+1);
  }
  printf("\n");
  for(int i=0;i<n;i++){
    printf(" [%c]   ",i+97);
  }
}

Pilha ***criamtrz(int n, int p) {
  if(1>=p || p>=5)
    return 0;
  srand(time(NULL));

  Pilha ***matriz;
  matriz = (Pilha ***)malloc(sizeof(Pilha **) * n);
  if (matriz != NULL) {
    for (int i = 0; i < n; i++) {
      matriz[i] = (Pilha**)malloc(sizeof(Pilha*) * n);
      for (int j=0;j<n;j++){
        matriz[i][j] = (Pilha*)malloc(sizeof(Pilha));
        *matriz[i][j]=NULL;
      }
    }
    int pessoas[p];
    char letras[4]={'A','B','C','D'};
    int32_t cores[4]={COR_VERMELHO_RGBA,COR_VERDE_RGBA,COR_AMARELO_RGBA,COR_AZUL_RGBA};
    int qtd=n*n;
    if (!((n==6 || n==9) && p==3)){
      qtd-=4;
    }
    qtd=floor(qtd/p);
    for(int i=0;i<p;i++){
      pessoas[i]=qtd;
    }

    for(int i=0;i<n;i++){
      for(int j=0;j<n;j++){
        (*matriz[i][j])=NULL;
      }
    }
    int meio= n/2;

    int r1=(((n*n)-4)%p==1);

    for(int i=0;i<n;i++){
      for(int j=0;j<n;j++){
        int pr=rand()%p;
        for(int k=0;k<p;k++){
          int canto=0;
          int cntr=0;
          if (!((n==6 || n==9) && p==3)){
            canto=((i==0 || i==n-1)&&(j==0 || j==n-1));//se estiver na (primeira ou na ultima linha) E na (primeira ou ultima coluna), eh um canto
            cntr=(r1 && i==meio && j==meio);//se o resto da divisão do (total de peças menos os cantos(4)) pela quantidade de pessoas for 1 E estiver na linha e coluna do meio(centro), tem que tirar a peça do centro
          }
          if(!canto && !cntr){
            if (pr==k){//pr=indice da pessoa aleatoria pessoa
              if(pessoas[k]>0){
                struct peca pcnv;
                pcnv.cor_hex=cores[k];
                pcnv.letra=letras[k];
                inserir(matriz[i][j],pcnv);
                pessoas[k]--;
              }
              else{
                pr=rand()%p;
                k=-1;
              }
            }
          }
        }
      }
    }
      return matriz;
    }
  return 0;
}

Pilha **juntaTd(Pilha***matriz,int n){
  Pilha** jnt4;
  jnt4=(Pilha**)malloc(sizeof(Pilha*)*4);
  if (jnt4!=NULL){
    for (int i=0;i<4;i++){
      jnt4[i]=(Pilha*)malloc(sizeof(Pilha));
      *jnt4[i]=NULL;
    }
    for (int i=0;i<n;i++){
      for (int j=0;j<n;j++){
        if(*matriz[i][j]!=NULL){
          if(*jnt4[letra(matriz[i][j])-'A']==NULL){
            *jnt4[letra(matriz[i][j])-'A']=*matriz[i][j];
            *matriz[i][j]=NULL;
          }
          else if(tamanho(matriz[i][j])>tamanho(jnt4[letra(matriz[i][j])-'A'])){
            colocaremcima(matriz[i][j],jnt4[letra(matriz[i][j])-'A']);
          }else{
            colocaremcima(jnt4[letra(matriz[i][j])-'A'],matriz[i][j]);
            *jnt4[letra(matriz[i][j])-'A']=*matriz[i][j];
            *matriz[i][j]=NULL;
          }

        }
      }
    }

  }
  return jnt4;

}

/*
int ilha(Pilha ***matriz, Par s, Par* vstds, int *pos,int n){
  int dx[] = {-1, 0, 1, -1, 1, -1, 0, 1};
  int dy[] = {-1, -1, -1, 0, 0, 1, 1, 1};
  vstds[*pos]=s;
  (*pos)++;
  int total;
  if ((*pos)==1){
    total=0;
  }else{
    total=(*matriz[s.x][s.y])->tmh;
  }
  Par dst;

  for (int w = 0; w < 8; w++) {
    dst.x = s.x+dx[w];
    dst.y = s.y+dy[w];
    if (dst.x < 0 || dst.y < 0 || dst.x >= n || dst.y >= n)
      continue;
    else if (*matriz[dst.x][dst.y] == NULL)
      continue;// ideia de jp
    else{
      if (Ta(vstds,dst,*pos))
        continue;
      total+=ilha(matriz,dst,vstds,pos,n);

    }
  }
  return total;

  }
*/

void vencedor(Pilha ***matriz,int n, char *c, int *maior, int *qtds){
  for (int i=0;i<n;i++){
    for (int j=0;j<n;j++){
      if(*matriz[i][j]!=NULL)
        qtds[(int) letra(matriz[i][j])-'A']+=tamanho(matriz[i][j]);
    }
  }
  int indmaior=0;
  for (int i=0;i<4;i++){
    if (qtds[i]>*maior){
      indmaior=i;
      *maior=qtds[i];
    }
  }
  *c=(char) indmaior+'A';
}

int empate(int *qtds,int maior){
  int a=2;
  for (int i=0;i<4;i++){
    if (qtds[i]==maior){
      a--;
    }
    if (a==0) break;
  }
  return (!a);
}

int jogo(){
  int n,p;

  char letra[4]={'A','B','C','D'};
  printf("Tamanho do tabuleiro nxn(5 a 10): ");
  scanf("%d",&n);
  while(!(n>=5 && n<=10)){
    printf("Tamanho do tabuleiro inválido, tente novamente nxn(5 a 10): ");
    scanf("%d",&n);
  }
  printf("\nQuantas pessoas(2 à 4): ");
  scanf("%d",&p);
  while(!(p>=2 && p<=4)){
    printf("Quantidade de pessoas inválida, tente novamente(2 a 4): ");
    scanf("%d",&p);
  }

  Pilha*** matriz=criamtrz(n,p);
  printaMatriz(matriz,n);
  int vez=0;
  while (1){
    if (!aindaJg(matriz, letra[vez], n)) {
      for (int i = vez; i < p - 1; i++) {
        letra[i] = letra[i + 1];
      }
      p--;
      if (p == 1) {
        char c;
        int maior=0;
        int qtds[4]={0,0,0,0};
        vencedor(matriz,n,&c,&maior,qtds);
        if (empate(qtds,maior)){
          printf("\n\n---     DEU EMPATE     ---\n");
        }else{
          printf("\n\n--- JOGADOR %c VENCEU! ---\n", c);
        }
        Pilha** jnt4=juntaTd(matriz,n);
        resultadoFinal(jnt4,n,maior,qtds);
        break;
      }
      vez = vez % p;
      continue;
    }
    printf("\n\n--- VEZ DO JOGADOR %c ---",letra[vez]);
    Par s=selecionar(matriz,letra[vez],n);
    Par dst=comer(matriz,s,letra[vez],n);
    system("clear");
    printaMatriz(matriz,n);
    vez=(vez+1)%p;

  }

  return 1;
}
