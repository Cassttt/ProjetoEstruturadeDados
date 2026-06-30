#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>
#undef max

/*
Projeto: Sistema de Gerenciamento de Pokemon

Estruturas implementadas:
- Lista Encadeada
- Tabela Hash
- Arvore AVL
- Bloom Filter
- Fenwick Tree

Funcionalidades:
- Insercao
- Busca
- Remocao
- Benchmark
- Estatisticas
*/
typedef struct {
    unsigned int id_pokemon;
    char nome[50];
    char tipo_1[20];
    char tipo_2[20];
    unsigned int hp;
    unsigned int attack;
    unsigned int defense;
    unsigned int speed;
} PokemonNormal;

typedef struct {
    unsigned int id_pokemon;
    char nome[50];
    char tipo_1[20];
    char tipo_2[20];
    unsigned int hp : 10;
    unsigned int attack : 10;
    unsigned int defense : 10;
    unsigned int speed : 10;
} Pokemon;
typedef struct NoAVL {
    Pokemon dado;
    struct NoAVL *esquerda;
    struct NoAVL *direita;
    int altura;
} NoAVL;

typedef struct NoLista {
    Pokemon dado;
    struct NoLista *proximo;
} NoLista;

NoLista* inserir_inicio_lista(NoLista *inicio, Pokemon novo_pokemon) {
    NoLista *novo_no = (NoLista*)malloc(sizeof(NoLista));
    if (novo_no == NULL) {
        printf("Erro: Faltou memória RAM para o vagão!\n");
        return inicio;
    }
    novo_no->dado = novo_pokemon;
    novo_no->proximo = inicio;
    return novo_no;
}
NoLista* buscar_pokemon_lista(NoLista *inicio, const char *nome_buscado) {
    NoLista *atual = inicio;
    while (atual != NULL) {
        if (strcmp(atual->dado.nome, nome_buscado) == 0) {
            return atual;
        }
        atual = atual->proximo;
    }

    return NULL;
}

#define TAMANHO_HASH 20000
unsigned int calcular_hash(const char *nome) {
    unsigned int hash = 5381;
    int c;
    while ((c = *nome++)) {
        hash = ((hash << 5) + hash) + c;
    }
    return hash % TAMANHO_HASH;
}
void inserir_hash(NoLista *tabela_hash[], Pokemon novo_pokemon) {
    unsigned int indice = calcular_hash(novo_pokemon.nome);
    tabela_hash[indice] = inserir_inicio_lista(tabela_hash[indice], novo_pokemon);
}
NoLista* buscar_pokemon_hash(NoLista *tabela_hash[], const char *nome_buscado) {
    unsigned int indice = calcular_hash(nome_buscado);
    NoLista *atual = tabela_hash[indice];
    while (atual != NULL) {
        if (strcmp(atual->dado.nome, nome_buscado) == 0) {
            return atual;
        }
        atual = atual->proximo;
    }

    return NULL;
}
int max(int a, int b) {
    return (a > b) ? a : b;
}
int altura(NoAVL *N) {
    if (N == NULL) return 0;
    return N->altura;
}
NoAVL* novoNoAVL(Pokemon pokemon) {
    NoAVL* no = (NoAVL*)malloc(sizeof(NoAVL));
    no->dado = pokemon;
    no->esquerda = NULL;
    no->direita = NULL;
    no->altura = 1;
    return no;
}
NoAVL* rotacaoDireita(NoAVL *y) {
    NoAVL *x = y->esquerda;
    NoAVL *T2 = x->direita;

    x->direita = y;
    y->esquerda = T2;

    y->altura = max(altura(y->esquerda), altura(y->direita)) + 1;
    x->altura = max(altura(x->esquerda), altura(x->direita)) + 1;
    return x;
}
NoAVL* rotacaoEsquerda(NoAVL *x) {
    NoAVL *y = x->direita;
    NoAVL *T2 = y->esquerda;

    y->esquerda = x;
    x->direita = T2;

    x->altura = max(altura(x->esquerda), altura(x->direita)) + 1;
    y->altura = max(altura(y->esquerda), altura(y->direita)) + 1;
    return y;
}
int getBalanceamento(NoAVL *N) {
    if (N == NULL) return 0;
    return altura(N->esquerda) - altura(N->direita);
}
NoAVL* inserir_avl(NoAVL* no, Pokemon pokemon) {
    if (no == NULL) return novoNoAVL(pokemon);
    if (pokemon.attack < no->dado.attack)
        no->esquerda = inserir_avl(no->esquerda, pokemon);
    else
        no->direita = inserir_avl(no->direita, pokemon);
    no->altura = 1 + max(altura(no->esquerda), altura(no->direita));
    int balance = getBalanceamento(no);
    if (balance > 1 && pokemon.attack < no->esquerda->dado.attack) return rotacaoDireita(no);
    if (balance < -1 && pokemon.attack >= no->direita->dado.attack) return rotacaoEsquerda(no);
    if (balance > 1 && pokemon.attack >= no->esquerda->dado.attack) {
        no->esquerda = rotacaoEsquerda(no->esquerda);
        return rotacaoDireita(no);
    }
    if (balance < -1 && pokemon.attack < no->direita->dado.attack) {
        no->direita = rotacaoDireita(no->direita);
        return rotacaoEsquerda(no);
    }
    return no;
}
NoAVL* buscar_avl_por_ataque(NoAVL *raiz, unsigned int ataque_buscado) {
    if (raiz == NULL || raiz->dado.attack == ataque_buscado) {
        return raiz;
    }
    if (raiz->dado.attack < ataque_buscado) {
        return buscar_avl_por_ataque(raiz->direita, ataque_buscado);
    }
    return buscar_avl_por_ataque(raiz->esquerda, ataque_buscado);
}
#define TAMANHO_BLOOM 10000
unsigned char bloom_filter[TAMANHO_BLOOM];
void inicializar_bloom() {
    memset(bloom_filter, 0, sizeof(bloom_filter));
}
unsigned int hash_bloom_1(const char *str) {
    unsigned int hash = 0;
    while (*str) hash = (hash << 5) + hash + *str++;
    return hash % TAMANHO_BLOOM;
}
unsigned int hash_bloom_2(const char *str) {
    unsigned int hash = 5381;
    int c;
    while ((c = *str++)) hash = ((hash << 5) + hash) + c;
    return hash % TAMANHO_BLOOM;
}
void inserir_bloom(const char *nome) {
    unsigned int indice1 = hash_bloom_1(nome);
    unsigned int indice2 = hash_bloom_2(nome);
    bloom_filter[indice1] = 1;
    bloom_filter[indice2] = 1;
}
int pertinencia_bloom(const char *nome) {
    unsigned int indice1 = hash_bloom_1(nome);
    unsigned int indice2 = hash_bloom_2(nome);
    if (bloom_filter[indice1] == 0 || bloom_filter[indice2] == 0) {
        return 0;
    }
    return 1;
}
#define TAMANHO_FENWICK 15001
int fenwick_tree[TAMANHO_FENWICK];

void inicializar_fenwick() {
    for (int i = 0; i < TAMANHO_FENWICK; i++) fenwick_tree[i] = 0;
}
void atualizar_fenwick(int indice, int valor, int n) {
    indice = indice + 1;
    while (indice <= n) {
        fenwick_tree[indice] += valor;
        indice += indice & (-indice);
    }
}
int soma_prefixada_fenwick(int indice) {
    int soma = 0;
    indice = indice + 1;
    while (indice > 0) {
        soma += fenwick_tree[indice];
        indice -= indice & (-indice);
    }
    return soma;
}

NoLista* remover_lista(NoLista *inicio, const char *nome) {
    NoLista *atual = inicio;
    NoLista *anterior = NULL;
    while (atual != NULL && strcmp(atual->dado.nome, nome) != 0) {
        anterior = atual;
        atual = atual->proximo;
    }

    if (atual == NULL) return inicio;
    if (anterior == NULL) {
        inicio = atual->proximo;
    } else {
        anterior->proximo = atual->proximo;
    }
    free(atual);
    return inicio;
}
void remover_hash(NoLista *tabela_hash[], const char *nome) {
    unsigned int indice = calcular_hash(nome);
    tabela_hash[indice] = remover_lista(tabela_hash[indice], nome);
}
NoAVL* minValorNo(NoAVL* node) {
    NoAVL* current = node;
    while (current->esquerda != NULL) current = current->esquerda;
    return current;
}
NoAVL* remover_avl(NoAVL* raiz, unsigned int ataque) {
    if (raiz == NULL) return raiz;
    if (ataque < raiz->dado.attack)
        raiz->esquerda = remover_avl(raiz->esquerda, ataque);
    else if (ataque > raiz->dado.attack)
        raiz->direita = remover_avl(raiz->direita, ataque);
    else {
        if ((raiz->esquerda == NULL) || (raiz->direita == NULL)) {
            NoAVL *temp = raiz->esquerda ? raiz->esquerda : raiz->direita;
            free(raiz);
            return temp;
        } else {
            NoAVL* temp = minValorNo(raiz->direita);
            raiz->dado = temp->dado;
            raiz->direita = remover_avl(raiz->direita, temp->dado.attack);
        }
    }
    if (raiz == NULL)
        return raiz;

    raiz->altura = 1 + max(
        altura(raiz->esquerda),
        altura(raiz->direita)
    );
    int balance = getBalanceamento(raiz);
    if (balance > 1 &&
        getBalanceamento(raiz->esquerda) >= 0)
        return rotacaoDireita(raiz);
    if (balance > 1 &&
        getBalanceamento(raiz->esquerda) < 0) {

        raiz->esquerda = rotacaoEsquerda(raiz->esquerda);
        return rotacaoDireita(raiz);
        }
    if (balance < -1 &&
        getBalanceamento(raiz->direita) <= 0)
        return rotacaoEsquerda(raiz);
    if (balance < -1 &&
        getBalanceamento(raiz->direita) > 0) {

        raiz->direita = rotacaoDireita(raiz->direita);
        return rotacaoEsquerda(raiz);
        }

    return raiz;
}
double calcular_ataque_medio(Pokemon pokedex[], int total_pokemons) {
    if (total_pokemons == 0) return 0;

    long long soma = 0;

    for (int i = 0; i < total_pokemons; i++) {
        soma += pokedex[i].attack;
    }
    return (double)soma / total_pokemons;
}
Pokemon* pokemon_mais_forte(Pokemon pokedex[], int total) {
    if(total == 0)
        return NULL;
    int indice_maior = 0;
    for(int i = 1; i < total; i++) {
        if(pokedex[i].attack > pokedex[indice_maior].attack) {
            indice_maior = i;
        }
    }
    return &pokedex[indice_maior];
}
void listar_pokemons_fortes(Pokemon pokedex[], int total, int limite) {
    printf("\n--- POKEMONS COM ATAQUE ACIMA DE %d ---\n", limite);
    int encontrados = 0;
    for(int i = 0; i < total; i++) {
        if(pokedex[i].attack > limite) {
            printf("%s - Ataque: %u\n",
                   pokedex[i].nome,
                   pokedex[i].attack);
            encontrados++;
            if(encontrados >= 20)
                break;
        }
    }
    printf("Exibidos %d resultados.\n", encontrados);
}
NoAVL* pokemon_mais_forte_avl(NoAVL *raiz) {
    if (raiz == NULL) return NULL;

    NoAVL *atual = raiz;

    while (atual->direita != NULL) {
        atual = atual->direita;
    }

    return atual;
}
void simular_latencia() {
    Sleep(100);
}
int main() {
    inicializar_fenwick();
    inicializar_bloom();
    NoAVL *raiz_avl = NULL;
    NoLista *tabela_hash[TAMANHO_HASH];
    for (int i = 0; i < TAMANHO_HASH; i++) {
        tabela_hash[i] = NULL;
    }
    srand(time(NULL));
    FILE *arquivo_csv = fopen("PokemonData.csv", "r");
    if (arquivo_csv == NULL) {
        printf("Erro: O arquivo não foi encontrado!\n");
        return 1;
    }
    Pokemon pokedex[15000];
    int total_pokemons = 0;
    char linha_1[1024];
    fgets(linha_1, sizeof(linha_1), arquivo_csv);
    NoLista *cabeca_da_lista = NULL;
    while (fgets(linha_1, sizeof(linha_1), arquivo_csv) != NULL && total_pokemons < 15000) {
        Pokemon original;
        char *token = strtok(linha_1, ",");
        if (token == NULL) continue;
        original.id_pokemon = atoi(token);
        token = strtok(NULL, ",");
        if (token != NULL) strcpy(original.nome, token);
        token = strtok(NULL, ",");
        if (token != NULL) strcpy(original.tipo_1, token);
        token = strtok(NULL, ",");
        if (token != NULL) strcpy(original.tipo_2, token);
        token = strtok(NULL, ",");
        if (token != NULL) original.hp = atoi(token);
        token = strtok(NULL, ",");
        if (token != NULL) original.attack = atoi(token);
        token = strtok(NULL, ",");
        if (token != NULL) original.defense = atoi(token);
        token = strtok(NULL, ",");
        token = strtok(NULL, ",");
        token = strtok(NULL, ",");
        if (token != NULL) original.speed = atoi(token);
        pokedex[total_pokemons] = original;
        total_pokemons++;
        atualizar_fenwick(total_pokemons, original.attack, 12000);
        cabeca_da_lista = inserir_inicio_lista(cabeca_da_lista, original);
        inserir_hash(tabela_hash, original);
        inserir_bloom(original.nome);
        raiz_avl = inserir_avl(raiz_avl, original);
        for (int i = 0; i < 14; i++) {
            if (total_pokemons >= 15000) break;
            Pokemon clone = original;
            if(rand() % 10 == 0) {
                clone.attack *= 3;
            }
            clone.attack = (clone.attack / 5) * 5;
            clone.hp = (clone.hp / 5) * 5;
            int variacao_hp = (rand() % 11) - 5;
            if (variacao_hp < 0 && (unsigned int)(-variacao_hp) >= clone.hp) clone.hp = 1; else clone.hp += variacao_hp;
            int variacao_atk = (rand() % 11) - 5;
            if (variacao_atk < 0 && (unsigned int)(-variacao_atk) >= clone.attack) clone.attack = 1; else clone.attack += variacao_atk;
            int variacao_def = (rand() % 11) - 5;
            if (variacao_def < 0 && (unsigned int)(-variacao_def) >= clone.defense) clone.defense = 1; else clone.defense += variacao_def;
            sprintf(clone.nome, "%s_Clone%d", original.nome, i + 1);
            pokedex[total_pokemons] = clone;
            total_pokemons++;
            atualizar_fenwick(total_pokemons, clone.attack, 12000);
            cabeca_da_lista = inserir_inicio_lista(cabeca_da_lista, clone);
            inserir_hash(tabela_hash, clone);
            inserir_bloom(clone.nome);
            raiz_avl = inserir_avl(raiz_avl, clone);
        }
    }
    fclose(arquivo_csv);
   int opcao = 0;
    char nome_input[50];
    unsigned int ataque_input;
    int qtd_fenwick;
    do {
        printf("\n=== PAINEL DE CONTROLE DO SISTEMA ===\n");
        printf("1. Inserir Novo Pokemon (Em todas as estruturas)\n");
        printf("2. Buscar e Comparar Tempo (Lista vs Hash)\n");
        printf("3. Buscar por Poder de Ataque (Arvore AVL)\n");
        printf("4. Verificar Existencia (Bloom Filter)\n");
        printf("5. Somar Ataques Acumulados (Fenwick Tree)\n");
        printf("6. Remover Pokemon (Lista, Hash e AVL)\n");
        printf("7. Executar Relatorio de Benchmarks Geral\n");
        printf("8. Calcular Ataque Medio\n");
        printf("9. Mostrar Pokemon Mais Forte\n");
        printf("10. Filtrar Pokemons Fortes\n");
        printf("11. Sair\n");
        if (scanf("%d", &opcao) != 1) {
            while (getchar() != '\n');
            opcao = 0;
        }
        switch(opcao) {
            case 1: {
                printf("Nome do novo Pokemon: ");
                scanf("%s", nome_input);
                printf("Poder de Ataque: ");
                scanf("%u", &ataque_input);

                Pokemon novo = {0};
                novo.id_pokemon = total_pokemons + 1;
                strcpy(novo.nome, nome_input);
                strcpy(novo.tipo_1, "Custom");
                strcpy(novo.tipo_2, "");
                novo.hp = 100;
                novo.attack = ataque_input;
                novo.defense = 50;
                novo.speed = 50;
                cabeca_da_lista = inserir_inicio_lista(cabeca_da_lista, novo);
                inserir_hash(tabela_hash, novo);
                inserir_bloom(novo.nome);
                raiz_avl = inserir_avl(raiz_avl, novo);
                total_pokemons++;
                atualizar_fenwick(total_pokemons + 1, novo.attack, 15000);
                printf("\n-> SUCESSO! '%s' inserido na base de dados.\n", nome_input);
                break;
            }
            case 2: {
                printf("Nome do Pokemon (ex: Pikachu_Clone5): ");
                scanf("%s", nome_input);

                printf("\n--- RESULTADO DA BUSCA EM TEMPO REAL ---\n");

                simular_latencia();
                clock_t i_lista = clock();
                NoLista *r_lista = buscar_pokemon_lista(cabeca_da_lista, nome_input);
                double t_lista = (double)(clock() - i_lista) / CLOCKS_PER_SEC;
                printf("Lista Encadeada : %.8f seg | %s\n", t_lista, r_lista ? "ENCONTRADO" : "FALHOU");

                simular_latencia();
                clock_t i_hash = clock();
                NoLista *r_hash = buscar_pokemon_hash(tabela_hash, nome_input);
                double t_hash = (double)(clock() - i_hash) / CLOCKS_PER_SEC;
                printf("Tabela Hash     : %.8f seg | %s\n", t_hash, r_hash ? "ENCONTRADO" : "FALHOU");
                break;
            }
            case 3: {
                printf("Digite o Ataque exato para buscar na AVL: ");
                scanf("%u", &ataque_input);
                if (ataque_input > 1023) {
                    printf("\nERRO: O ataque maximo permitido e 1023.\n");
                    break;
                }
                simular_latencia();
                clock_t i_avl = clock();
                NoAVL *r_avl = buscar_avl_por_ataque(raiz_avl, ataque_input);
                double t_avl = (double)(clock() - i_avl) / CLOCKS_PER_SEC;

                if (r_avl) {
                    printf("Encontrado: %s com %u de Ataque (Tempo: %.8f seg)\n", r_avl->dado.nome, ataque_input, t_avl);
                } else {
                    printf("Nenhum Pokemon com esse ataque na AVL.\n");
                }
                break;
            }
            case 4: {
                printf("Nome para verificar no Bloom Filter: ");
                scanf("%s", nome_input);
                if (pertinencia_bloom(nome_input)) {
                    printf("-> O Pokemon TALVEZ esteja na base (Match no filtro de bits).\n");
                } else {
                    printf("-> O Pokemon COM CERTEZA ABSOLUTA NAO esta na base.\n");
                }
                break;
            }
            case 5: {
                printf("Quer somar os ataques dos primeiros quantos Pokemons? (Max %d): ", total_pokemons);
                scanf("%d", &qtd_fenwick);
                if (qtd_fenwick > 0 && qtd_fenwick <= total_pokemons) {
                    printf("Soma total (Tempo O(log n)): %d\n", soma_prefixada_fenwick(qtd_fenwick - 1));
                } else {
                    printf("Quantidade invalida.\n");
                }
                break;
            }
            case 6: {
                printf("Nome do Pokemon para remover da Lista e Hash: ");
                scanf("%s", nome_input);
                cabeca_da_lista = remover_lista(cabeca_da_lista, nome_input);
                remover_hash(tabela_hash, nome_input);

                printf("Ataque do Pokemon para remover da AVL: ");
                scanf("%u", &ataque_input);
                raiz_avl = remover_avl(raiz_avl, ataque_input);

                printf("-> Remocoes executadas nas 3 estruturas!\n");
                break;
            }
            case 7: {
                printf("\n==================================================\n");
                printf("           RELATORIO DE DESEMPENHO GERAL          \n");
                printf("==================================================\n");

                const char *alvo_bench = pokedex[0].nome;
                unsigned int ataque_bench = pokedex[0].attack;
                clock_t i_l = clock();
                for(int i = 0; i < 10000; i++) {
                    buscar_pokemon_lista(cabeca_da_lista, alvo_bench);
                }
                double t_l = (double)(clock() - i_l) / CLOCKS_PER_SEC;
                printf("[Lista Encadeada] Tempo de busca : %.8f segundos\n", t_l);
                clock_t i_h = clock();
                for(int i = 0; i < 1000000; i++) {
                    buscar_pokemon_hash(tabela_hash, alvo_bench);
                }
                double t_h = (double)(clock() - i_h) / CLOCKS_PER_SEC;
                printf("[Tabela Hash]     Tempo de busca : %.8f segundos\n", t_h);
                clock_t i_a = clock();
                for(int i = 0; i < 1000000; i++) {
                    buscar_avl_por_ataque(raiz_avl, ataque_bench);
                }
                double t_a = (double)(clock() - i_a) / CLOCKS_PER_SEC;
                printf("[Arvore AVL]      Tempo de busca : %.8f segundos\n", t_a);
                clock_t i_b = clock();
                volatile int soma_b = 0;
                for(int i = 0; i < 1000000; i++) {
                    soma_b += pertinencia_bloom(alvo_bench);
                }
                double t_b = (double)(clock() - i_b) / CLOCKS_PER_SEC;
                printf("[Bloom Filter]    Tempo de teste : %.8f segundos\n", t_b);
                clock_t i_f = clock();
                volatile int soma_f = 0;
                for(int i = 0; i < 1000000; i++) {
                    soma_f += soma_prefixada_fenwick(500);
                }
                double t_f = (double)(clock() - i_f) / CLOCKS_PER_SEC;
                printf("[Fenwick Tree]    Tempo de soma  : %.8f segundos\n", t_f);
                printf("\n--- ANALISE DE ESCALABILIDADE ---\n");
                printf("Dataset utilizado: %d registros\n", total_pokemons);
                if(total_pokemons >= 10000)
                    printf("O sistema foi validado com mais de 10.000 registros.\n");
                printf("A Lista Encadeada apresenta crescimento linear O(n).\n");
                printf("A AVL apresenta crescimento logaritmico O(log n).\n");
                printf("A Tabela Hash apresenta tempo medio constante O(1).\n");
                printf("Bloom Filter e Fenwick Tree mantem operacoes eficientes mesmo em grandes volumes.\n");
                printf("\n--- ANALISE DE OTIMIZACAO DE MEMORIA (RAM) ---\n");
                size_t tam_normal = sizeof(PokemonNormal);
                size_t tam_otimizado = sizeof(Pokemon);
                size_t economia_por_registro = tam_normal - tam_otimizado;
                size_t economia_total = economia_por_registro * total_pokemons;
                printf("Tamanho do Pokemon (Sem Otimizacao): %zu bytes\n", tam_normal);
                printf("Tamanho do Pokemon (Com Bitfields)  : %zu bytes\n", tam_otimizado);
                printf("Economia real por cada registro     : %zu bytes\n", economia_por_registro);
                printf("Economia total na Pokedex (%d registros) : %zu bytes (~%.2f KB)\n", total_pokemons, economia_total, (double)economia_total / 1024.0);
                printf("==================================================\n");
                break;
            }
            case 8: {
                simular_latencia();
                double media = calcular_ataque_medio(pokedex, total_pokemons);
                printf("\n--- ESTATISTICA GERAL ---\n");
                printf("Ataque medio da base: %.6f\n", media);
                break;
            }
            case 9: {
                simular_latencia();
                NoAVL *forte = pokemon_mais_forte_avl(raiz_avl);

                if (forte != NULL) {
                    printf("\n--- POKEMON MAIS FORTE (AVL) ---\n");
                    printf("Nome: %s\n", forte->dado.nome);
                    printf("Ataque: %u\n", forte->dado.attack);
                } else {
                    printf("Arvore vazia.\n");
                }
                break;
            }
            case 10: {
                int limite;
                printf("Ataque minimo: ");
                scanf("%d", &limite);
                listar_pokemons_fortes(
                    pokedex,
                    total_pokemons,
                    limite
                );
                break;
            }
            case 11:
                printf("Desligando o simulador.\n");
                break;
            default:
                printf("Opcao invalida! Escolha de 1 a 8.\n");
        }
    } while(opcao != 11);
    return 0;
}