#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <time.h>
int tabuleiro1(int jogo[][9])
{
    srand(time(NULL));
    int i,c,aux;
        for (i=0;i<9;i++){
            for (c=0;c<9;c++){
                jogo[i][c]=(i*3+i/3+c)%9+1;
            }
    }
    for (aux=0;aux<50;aux++){
    i=rand()%9;
    c=rand()%9;
    jogo[i][c]=0;
    }
}
int verificador0(int jogo[][9])
{
    int zero=0,i,j;
    for (i=0;i<9;i++){
        for(j=0;j<9;j++){
            if (jogo[i][j]==0)
                zero++;
        }
    }
    if (zero==0)
        return 0;
    return 1;
}
int validadorB(int jogo[][9])
{
    int L,l,l2,C,c,c2;
    for (L=0;L<3;L++)
        for (C=0;C<3;C++)
            for (l=L*3;l<L*3+3;l++)
                for (c=C*3;c<C*3+3;c++)
                    for (l2=L*3;l2<L*3+3;l2++)
                        for (c2=C*3;c2<C*3+3;c2++)
                            if (l!=l2||c!=c2)
                                if (jogo[l][c]!=0&&jogo[l][c]==jogo[l2][c2]&&jogo[l2][c2]!=0)
                                return 0;
    return 1;
}

int validadorL(int jogo[][9])
{
    int j,k,i;
    for (i=0;i<9;i++){
        for (j=0;j<9;j++){
            for(k=j+1;k<9;k++){
                if ((jogo[i][k]!=0&&jogo[i][j]!=0&&jogo[i][j]==jogo[i][k])||(jogo[j][i]!=0&&jogo[k][i]!=0&&jogo[j][i]==jogo[k][i]))
                    return 0;
            }
        }
    }
    return 1;
}
int inicio()
{
    int start;
    printf("\t____________________\n");
    printf("\t_______SUDOKU_______\n");
    printf("\t____________________\n");
    printf("\t_[1]Inicio_[2]Sair__\n\t");
    scanf("%d",&start);
    return (start);
}
void impressao(int jogo[][9])
{
    int i,j;
    printf("\n");
    for (i=0;i<9;i++){
        printf("\n");
        if (i==3||i==6)
            printf("=====================================\n");
        else if(i>0&&i<9)
            printf("-------------------------------------\n");
        for (j=0;j<9;j++){
            if(j==3||j==6)
                printf("//");
            else if(j>0&&j<9)
                printf("|");
            printf(" %d ",jogo[i][j]);
        }
    }
    printf("\n\n");
}

int main()
{
    setlocale(LC_ALL,"");
    int jogo[9][9]={0},start,vit,l=0,c=0,vit2,vit3,ver;
    do{
    vit=0;
    vit2=0;
    vit3=0;
    start=inicio();
    system("cls");
    switch (start){
    case 1:
    tabuleiro1(jogo);
    do{
    impressao(jogo);
    vit=validadorL(jogo);
    vit2=validadorB(jogo);
        if (vit==0||vit2==0){
            printf("Derrota\n");
            vit3+=1;
        }
        else if(vit==1&&vit2==1){
            ver=verificador0(jogo);
            if (ver==0){
                printf("você venceu!!!");
                vit3+=1;
            }
        }
    if(vit3==0){
    printf("digite uma coordenada: [L][C]\n");
    scanf("%d%d",&l,&c);
    printf("Digite um número: ");
    scanf("%d", &jogo[l-1][c-1]);
    system("cls");
    }
    }while (vit3!=1);
    break;
    case 2:
    printf("\tsaindo...");
    break;
    default:
        printf("\tdigito incorreto");
    }
    }while (start!=2);
    return 0;
}
