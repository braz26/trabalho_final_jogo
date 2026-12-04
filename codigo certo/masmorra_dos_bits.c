#include <stdio.h> 
#include <stdlib.h> 
#include <time.h>

#define TAM 4
#define QTD_MONSTROS 3 
#define OURO_MINIMO 30 

struct Heroi {
    char nome[30];
    int vida;
    int ouro;
    int pocoes;
    int linha;
    int coluna;
};

//struct do monstro: junta os dados de cada tipo de monstro
struct Monstro {
    char nome[20];
    int vida;
    int dano;
};

//limpa o que sobrou digitado no teclado
void limparBuffer() {
    int c;
    c = getchar();
    while (c != '\n' && c != EOF)
        c = getchar();
}

//le um numero e so aceita se estiver entre o minimo e o maximo
//minimo e maximo chegam por valor (copias)
int lerOpcao(int minimo, int maximo) {
    int numero, resultado;
    resultado = scanf("%d", &numero);
    while (resultado != 1 || numero < minimo || numero > maximo) {
        if (resultado == EOF)
            exit(0);
        limparBuffer();
        printf("opcao invalida, digite de %d a %d: ", minimo, maximo);
        resultado = scanf("%d", &numero);
    }
    limparBuffer();
    return numero;
}

//ponteiro de int: recebe o endereco da vida e altera a original
void curar(int *vida, int valor) {
    *vida = *vida + valor;
    if (*vida > 100)
        *vida = 100;
}

//ponteiro de struct: recebe o endereco do heroi e altera o heroi original
//retorna 1 se a pocao foi usada e 0 se nao foi
int usarPocao(struct Heroi *heroi) {
    if (heroi->pocoes == 0) {
        printf("voce nao tem pocoes\n");
        return 0;
    }
    if (heroi->vida == 100) {
        printf("sua vida ja esta cheia\n");
        return 0;
    }
    heroi->pocoes--;
    curar(&heroi->vida, 30);
    printf("voce usou uma pocao e ficou com %d de vida\n", heroi->vida);
    return 1;
}

//passagem por valor: h e so uma copia, entao aqui so da para ler
void mostrarStatus(struct Heroi h) {
    printf("\n=== status de %s ===\n", h.nome);
    printf("vida: %d/100\n", h.vida);
    printf("ouro: %d (precisa de %d para abrir a saida)\n", h.ouro, OURO_MINIMO);
    printf("pocoes: %d\n", h.pocoes);
    printf("posicao: linha %d, coluna %d\n", h.linha + 1, h.coluna + 1);
}

//percorre o vetor de monstros com for
void mostrarMonstros(struct Monstro monstros[]) {
    int i;
    printf("\n=== monstros da masmorra ===\n");
    for (i = 0; i < QTD_MONSTROS; i++) {
        printf("%d - %s | vida: %d | dano: %d\n", i + 1, monstros[i].nome, monstros[i].vida, monstros[i].dano);
    }
}

//percorre a matriz com dois for (um para linha e outro para coluna)
void mostrarMapa(int mapa[TAM][TAM], int visitado[TAM][TAM], struct Heroi h) {
    int i, j;
    printf("\n=== mapa da masmorra ===\n\n");
    for (i = 0; i < TAM; i++) {
        for (j = 0; j < TAM; j++) {
            if (i == h.linha && j == h.coluna)
                printf("[@] ");
            else if (mapa[i][j] == 4)
                printf("[S] ");
            else if (visitado[i][j] == 1)
                printf("[.] ");
            else
                printf("[?] ");
        }
        printf("\n");
    }
    printf("\n@ = voce | S = saida | . = sala visitada | ? = sala desconhecida\n");
}

//sorteia salas vazias e coloca la o codigo recebido (1 monstro, 2 bau, 3 pocao)
void colocarNoMapa(int mapa[TAM][TAM], int codigo, int quantidade) {
    int colocados = 0, linha, coluna;
    while (colocados < quantidade) {
        linha = rand() % TAM;
        coluna = rand() % TAM;
        //so coloca se a sala estiver vazia e nao for a sala onde o heroi comeca
        if (mapa[linha][coluna] == 0 && !(linha == 0 && coluna == 0)) {
            mapa[linha][coluna] = codigo;
            colocados++;
        }
    }
}

//zera as duas matrizes e depois coloca a saida, os monstros, os baus e as pocoes
void preencherMapa(int mapa[TAM][TAM], int visitado[TAM][TAM]) {
    int i, j;
    for (i = 0; i < TAM; i++) {
        for (j = 0; j < TAM; j++) {
            mapa[i][j] = 0;
            visitado[i][j] = 0;
        }
    }
    mapa[TAM - 1][TAM - 1] = 4; //a saida fica sempre no canto de baixo
    colocarNoMapa(mapa, 1, 3);
    colocarNoMapa(mapa, 2, 3);
    colocarNoMapa(mapa, 3, 2);
}

//heroi vem por endereco (a vida dele muda) e monstro vem por valor (so a copia leva dano)
void batalha(struct Heroi *heroi, struct Monstro monstro) {
    int escolha, ataque, gastou;
    printf("\num %s apareceu! (vida %d, dano %d)\n", monstro.nome, monstro.vida, monstro.dano);
    while (monstro.vida > 0 && heroi->vida > 0) {
        printf("\nsua vida: %d | vida do %s: %d\n", heroi->vida, monstro.nome, monstro.vida);
        printf("1 - atacar\n2 - usar pocao\nescolha: ");
        escolha = lerOpcao(1, 2);
        gastou = 1; //1 = o turno foi gasto
        if (escolha == 1) {
            ataque = 8 + rand() % 8; //dano de 8 a 15
            monstro.vida = monstro.vida - ataque;
            printf("voce causou %d de dano\n", ataque);
        }
        else {
            gastou = usarPocao(heroi);
        }
        //o monstro so ataca se o turno foi gasto e ele ainda estiver vivo
        if (gastou == 1 && monstro.vida > 0) {
            heroi->vida = heroi->vida - monstro.dano;
            printf("o %s causou %d de dano em voce\n", monstro.nome, monstro.dano);
        }
    }
    if (heroi->vida <= 0)
        heroi->vida = 0;
    else {
        heroi->ouro = heroi->ouro + 5;
        printf("\nvoce derrotou o %s e ganhou 5 de ouro!\n", monstro.nome);
    }
}

//ve o que tem na sala onde o heroi esta e decide o que acontece
void entrarNaSala(int mapa[TAM][TAM], struct Heroi *heroi, struct Monstro monstros[]) {
    int sala, sorteio, ouro;
    sala = mapa[heroi->linha][heroi->coluna];
    if (sala == 1) {
        sorteio = rand() % QTD_MONSTROS;
        batalha(heroi, monstros[sorteio]);
        mapa[heroi->linha][heroi->coluna] = 0; //a sala fica vazia depois da luta
    }
    else if (sala == 2) {
        ouro = 10 + rand() % 11; //de 10 a 20 de ouro
        heroi->ouro = heroi->ouro + ouro;
        printf("\nvoce abriu um bau e achou %d de ouro!\n", ouro);
        mapa[heroi->linha][heroi->coluna] = 0;
    }
    else if (sala == 3) {
        heroi->pocoes++;
        printf("\nvoce achou uma pocao! agora tem %d\n", heroi->pocoes);
        mapa[heroi->linha][heroi->coluna] = 0;
    }
    else if (sala == 4) {
        if (heroi->ouro < OURO_MINIMO)
            printf("\nvoce achou a saida, mas a porta esta trancada. precisa de %d de ouro e voce tem %d\n", OURO_MINIMO, heroi->ouro);
    }
    else {
        printf("\na sala esta vazia\n");
    }
}

//pergunta a direcao, confere se nao bate na parede e anda
void andar(struct Heroi *heroi, int mapa[TAM][TAM], int visitado[TAM][TAM], struct Monstro monstros[]) {
    int direcao, novaLinha, novaColuna;
    printf("\n1 - norte (cima)\n2 - sul (baixo)\n3 - oeste (esquerda)\n4 - leste (direita)\nescolha: ");
    direcao = lerOpcao(1, 4);
    novaLinha = heroi->linha;
    novaColuna = heroi->coluna;
    if (direcao == 1)
        novaLinha--;
    else if (direcao == 2)
        novaLinha++;
    else if (direcao == 3)
        novaColuna--;
    else
        novaColuna++;

    if (novaLinha < 0 || novaLinha >= TAM || novaColuna < 0 || novaColuna >= TAM) {
        printf("\ntem uma parede ai, escolha outra direcao\n");
    }
    else {
        heroi->linha = novaLinha;
        heroi->coluna = novaColuna;
        visitado[novaLinha][novaColuna] = 1;
        entrarNaSala(mapa, heroi, monstros);
    }
}

int main() {
    struct Heroi heroi;
    //vetor de structs: guarda os tres tipos de monstro (nome, vida, dano)
    struct Monstro monstros[QTD_MONSTROS] = {
        {"slime", 20, 10},
        {"esqueleto", 30, 15},
        {"dragao", 45, 20}
    };
    int mapa[TAM][TAM]; //o que existe em cada sala
    int visitado[TAM][TAM]; //1 se o heroi ja passou pela sala
    int opcao, fim = 0; //fim: 0 jogando, 1 venceu, 2 morreu, 3 saiu

    srand(time(NULL));

    printf("=== masmorra dos bits ===\n");
    printf("voce esta preso em uma masmorra 4x4 cheia de monstros.\n");
    printf("objetivo: juntar %d de ouro (baus e monstros) e chegar na saida [S].\n", OURO_MINIMO);
    printf("se a sua vida chegar a zero, voce perde.\n\n");
    printf("qual o nome do seu heroi? ");
    if (scanf("%29s", heroi.nome) != 1)
        exit(0);
    limparBuffer();

    heroi.vida = 100;
    heroi.ouro = 0;
    heroi.pocoes = 1;
    heroi.linha = 0;
    heroi.coluna = 0;
    preencherMapa(mapa, visitado);
    visitado[0][0] = 1;

    do {
        printf("\n=== menu ===\n");
        printf("1 - andar pela masmorra\n");
        printf("2 - ver mapa\n");
        printf("3 - ver status do heroi\n");
        printf("4 - usar pocao\n");
        printf("5 - ver monstros\n");
        printf("0 - sair\n");
        printf("escolha: ");
        opcao = lerOpcao(0, 5);

        switch (opcao) {
            case 1:
                andar(&heroi, mapa, visitado, monstros);
                if (heroi.vida <= 0)
                    fim = 2;
                else if (mapa[heroi.linha][heroi.coluna] == 4 && heroi.ouro >= OURO_MINIMO)
                    fim = 1;
                break;
            case 2:
                mostrarMapa(mapa, visitado, heroi);
                break;
            case 3:
                mostrarStatus(heroi);
                break;
            case 4:
                usarPocao(&heroi);
                break;
            case 5:
                mostrarMonstros(monstros);
                break;
            case 0:
                fim = 3;
                break;
        }
    } while (fim == 0);

    if (fim == 1)
        printf("\nvoce abriu a porta! %s escapou da masmorra com %d de ouro e %d de vida. parabens!\n", heroi.nome, heroi.ouro, heroi.vida);
    else if (fim == 2)
        printf("\n%s nao resistiu aos ferimentos... fim de jogo\n", heroi.nome);
    else
        printf("\njogo encerrado\n");
}