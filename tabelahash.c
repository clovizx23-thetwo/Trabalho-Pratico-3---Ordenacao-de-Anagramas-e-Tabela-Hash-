#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "tabelahash.h"

//Pra não precisar calcular TODAS as listas de novo e calcular cada chave
//Cada posição do vetor é um ponteiro pra uma lista (posições vazias e os grupos com uma palavra só vão ser ignorados)
typedef struct {
    EntradaHASH *entradaTabela;//ponteiro para a ENTRADA da TABELA
    int tamanhoDaKey;//tamanho da chave daquela lista
} RadixPortas;

int HashInicializar(TabelaHASH *hTabela, int capacidadeInicial){
    
    if(!hTabela || capacidadeInicial <= 0) return -1;

    hTabela->listaDeAnagramas = calloc(capacidadeInicial, sizeof(EntradaHASH));
    //vetor de EntradaHASH's, com chaves
    /*só os ponteiros *chave vão começar NULL, usando calloc fica melhor
    para gerenciar e não precisar fazer 2 cofirmações de existência*/
    
    if(hTabela->listaDeAnagramas == NULL){
        hTabela->capacidadeTotal = 0; 
        hTabela->quantidade = 0;

        return -1;//deu ruim
    }
    
    hTabela->capacidadeTotal = capacidadeInicial; 
    hTabela->quantidade = 0;

    //ja defino pesos fixos pra evitar inconsistencias na busca pelas chaves
    //por exemplo: definir um indice para busca e ser devolvido um aleatorio (ERRO)

    //inicilaizando cada ponteiro da tabela com NULL
    for(int i = 0; i < hTabela->capacidadeTotal; i++){
        hTabela->listaDeAnagramas[i].chave = NULL;
        hTabela->listaDeAnagramas[i].palavrasLista = NULL;
    }

    //gera os pesos aleatórios 1 vez apenas na criação da tabela
    srand(time(NULL));

    for(int j = 0; j < TAM_PESOS; j++){
        hTabela->pesos[j] = 1 + rand() % 100;//valores de pesos gerados entre 1 e 100
    }

    return 1;// deu bom
}

/*
As letras das palavras devem ser ORDENADAS antes de chamar esta função aqui
receber palavras normalizadas e previamente ordenadas,
considerando uma tabela devidamente inicializada.
*/
int StringEmChaveTransformers(TabelaHASH *hTabela, char *palavraChave){
    unsigned int soma = 0;//no código do professor Pedro (soma sempre positiva)
    int tamanhoString = strlen(palavraChave);

    for(int k = 0; k < tamanhoString; k++){
        soma += (unsigned char) palavraChave[k] * hTabela->pesos[k % TAM_PESOS];
        //TAM_PESOS = 5
    }
    //reutiliza os 5 pesos gerados la na inicialização
    //as palavras que são angramas entre si têm a MESMA CHAVE quando estão ORDENADAS

    return soma % hTabela->capacidadeTotal;
}

//função que tá no slide do professor
/*
modifiquei ela para retornar também o índice onde a CHAVE foi encontrada
por que facilitará na necessidade de inerir uma palavra nova
*/
int HashLocalizaPosicao(TabelaHASH *hTabela, char *palavraChave, int *achou){
    
    if(!hTabela || !palavraChave) return -1;
    if(!hTabela->listaDeAnagramas || hTabela->capacidadeTotal <= 0) return -1;

    if(!achou) return -1;//prevenção de ponteiro NULL
    *achou = 0;//caso não encontre uma chave EXISTENTE

    int index = 0;
    int posicaoCalculada;
    int inicio = StringEmChaveTransformers(hTabela, palavraChave);
    //transforma a string em chave na busca

    while(index < hTabela->capacidadeTotal){
        
        posicaoCalculada = ((unsigned int) inicio + index) % hTabela->capacidadeTotal;
        // o unsigned dobra a capacidade de valroes positivos do int, conforme o professor explicou

        //se achou uma posição vazia
        if(hTabela->listaDeAnagramas[posicaoCalculada].chave == NULL)
            return posicaoCalculada;
            //para inserir uma NOVA CHAVE quando não existir uma lista do tipo correspondente ao anagrama
        
        //se a as strings forem IGUAIS strcmp == 0
        if(strcmp(hTabela->listaDeAnagramas[posicaoCalculada].chave, palavraChave) == 0){
            *achou = 1;//para uma lista já existente
            return posicaoCalculada;
        }

        //caso de COLISÃO continua a verificação com a próxima posição
        index++;
    }

    //se a tabela tá cheia
    return -1;
}

/*
Entrada vazia: chave == NULL
apenas 1 condição para representar posição livre na tabela.

A LISTA: armazena as palavras originais (não ordenadas) que são anagramas entre si.
AS CHAVES: servem para localizar a lista correspondente.
*/
int HashInserir(TabelaHASH *hTabela, char *palavraChave, char *palavraNova){

    if(!hTabela || !palavraChave || !palavraNova) return -1;

    int achouNaExistente = 0;// 1 se achou
    int posicaoNaHash;
    int resultado;//1: inserido, 0: repetido, -1: erro

    EntradaHASH *entradaH;//comunicador entre o TAD da Tabela Hash e o TAD lista

    posicaoNaHash = HashLocalizaPosicao(hTabela, palavraChave, &achouNaExistente);
    //recebe o indice onde achou e se achou (Hash Pesquisa Adaptada)

    if(posicaoNaHash == -1)
        return -1;

    entradaH = &hTabela->listaDeAnagramas[posicaoNaHash];
    //passa o indice(endereço) da tabela hash onde a tabela de anagramas encontrada está

    //SITUAÇÃO 1 - se a chave existe e foi encontarda, já insere na lista corresp.
    if(achouNaExistente == 1){
        resultado = listaInserirUnica(entradaH->palavrasLista, palavraNova);//funcao da Lista para inserir a palavra NORMAL na lista de anagramas
        //'entradaH->palavrasLista' é do tipo 'Lista' - então usa ela pra comunicação entre o TAD Lista
        return resultado;//retorna para verificação (-1 se nn deu)
    }
    //SITUAÇÃO 2 - se a chave AINDA NÃO EXISTE e preciso inserir na TABELA
    else {
    //se não tem alguma existente e tiver uma posição livre na tabela para inserir
        char *novaChave = malloc(strlen(palavraChave) + 1);//+1 para o '/0'

        if(!novaChave) return -1;

        //passa a nova PALAVRA CHAVE ORDENADA para a chave da nova lista que vai ser criada
        strcpy(novaChave, palavraChave);
        
        //Cria a LISTA
        Lista *ListaNova = listaCria();

        if(!ListaNova){
            free(novaChave);
            return -1;
        }

        //funcao da Lista para inserir a PALAVRA NOVA na lista de anagramas que foi criada
        resultado = listaInserirUnica(ListaNova, palavraNova);//retorna 1 se deu CERTO (se o grupo foi criado)
        
        //se deu ruim (resultado = -1) lebera tudo e finaliza
        if(resultado != 1){
            listaLiberar(ListaNova);
            free(novaChave);
            return -1;
        }

        entradaH->chave = novaChave;//passa a novaChave já atualizada pra chave da NOVA LISTA
        entradaH->palavrasLista = ListaNova;//tranfere a NOVA LISTA para a TABELA
        
        hTabela->quantidade++;//aumenta a quantidade de ITENS da TABELA
        
        return 1;//deu CERTO
    }
}

/*
PARA O RADIX:
Os dígitos serão substituídos por caracteres.
*/
int IndicesDasLetras(RadixPortas radix, int posicao){//transformar cada caractere da palavra como uma posição (índice numérico pra um caractere)
    
    if(posicao >= radix.tamanhoDaKey)
        return 0;
    /*como a função retorna um indice, o indice 0 vai representar
    uma palavra menor que a maior, SEM CARACTERE nessa posição (anterior à letra 'a')*/

    //Guarda o índice numérico do caracter na palavra chave (posição de uma letra)
    int index = radix.entradaTabela->chave[posicao] - 'a' + 1;

    return index;
}

/*
Usaremos novamente o Counting Sort, mas agora para ordenar as
CHAVES DA TABELA HASH, conforme a ordem alfabética delas.

A ordenação começará pela última posição da maior chave e terminará na primeira posição.
O objetivo é trabalhar com um vetor auxiliar VetorRadix onde as entradas da Tabela serão índices.
*/

void CoutingSortCaracteres(RadixPortas *vetorRadix, RadixPortas *vetorAuxB, int tamanhoVetorRadix, int posicaoChaveNaTabela){

    int countingOcorrencias[27] = {0};//26 letras + 1 posição para o índice 0 (talvez seja uma palavra menor que a maior)
    int index = 0;

    //contagem dos CARACTERES da palavra que está na posição 'i' do vetorRadix, na posição 'posicaoChaveNaTabela' da palavra
    for(int i = 0; i < tamanhoVetorRadix; i++){

        index = IndicesDasLetras(vetorRadix[i], posicaoChaveNaTabela);
        //o vetorRadix é um vetor de estruturas RadixPortas, que tem PONTEIROS pra EntradaHASH

        countingOcorrencias[index]++;
    }

    /*acumula quantas vezes cada letra apareceu (das 26 letras), para saber
    a posição final de cada uma delas no vetor auxiliar*/
    for(int i = 1; i < 27; i++){
        countingOcorrencias[i] += countingOcorrencias[i - 1];
    }//vai servir pra descobrir onde colocar cada letra no vetor em ordem alfabética

    int indexAux;
    //vai percorrer o vetorRadix de trás pra frente, garantir a estabilidade do algoritmo
    //DECREMENTAR o vetor de Ocorrencias impede a sobrescrita no vetorAuxB
    for(int tf = tamanhoVetorRadix - 1; tf >= 0; tf--){

        indexAux = IndicesDasLetras(vetorRadix[tf], posicaoChaveNaTabela);

        countingOcorrencias[indexAux]--;//decrementa a contagem de ocorrências da letra que está sendo processada

        int indexFinal = countingOcorrencias[indexAux];//pega a posição decisiva do índice da letra no vetor auxiliar

        vetorAuxB[indexFinal] = vetorRadix[tf];//o resultado da ordenação vai ser armazenado no vetor auxiliar
    }

    //a próxima passagem do Counting Sort vai receber o resultado da passagem anterior.
    for(int copia = 0; copia < tamanhoVetorRadix; copia++){
        vetorRadix[copia] = vetorAuxB[copia];
        //copia o vetor auxiliar de volta pro vetor original
    }
}

/*
Usa o Counting Sort para ordenar as CHAVES da Tabela Hash, conforme a ordem alfabética delas.

Movimentar as estruturas do vetorRadix durante a ordenação
sem alterar as posições originais da Tabela Hash.
*/
bool RadixSortSonGoku(RadixPortas *vetorRadix, int tamanhoVetorRadix, int tamanhoMaiorChave){
    
    if(!vetorRadix) return false;

    if(tamanhoMaiorChave <= 1)//pode estar VAZIO, com ZERO elementos OU com valor NEGATIVADO
        return true;

    RadixPortas *vetorAuxB = malloc(sizeof(RadixPortas) * tamanhoVetorRadix);

    if(!vetorAuxB) return false;

    //O RADIX só coordena as operações do Counitng
    for(int posicaoChaveNaTabela = tamanhoMaiorChave; posicaoChaveNaTabela >= 0; posicaoChaveNaTabela--){
        //se tamanhoMaiorChave == 8, o Counting vai ser chamado 8 vezes (indices: 0 a 7 da palavra chave)
        CountingSortCaracteres(vetorRadix, vetorAuxB, tamanhoVetorRadix, posicaoChaveNaTabela);
        //em cada chamada, todos grupos serão ordenados considerando os caracateres DAQUELA posição específica
    }

    free(vetorAuxB);//é usado só uma vez pra cada passagem do Counting (REUTILIZADO)

    return true;
}

void HashImprimeNaOrdem(TabelaHASH *hTabela){
    
    if(!hTabela || !hTabela->listaDeAnagramas) return;
    if(hTabela->tamanho == 0) return;

    //ALOCAÇÃO do 'vetorRadix', que armazena as entradas da Tabela Hash
    RadixPortas *vetorRadix = malloc(sizeof(RadixPortas) * hTabela->quantidade);
    //o tamanho do vetorRadix é coerente com o tamanho ATUAL da tabela (qtd de Listas existentes)

    if(!vetorRadix) return;

    //controle da tabela: maior chave e tamanho do vetorRadix
    int tamanhoVetorRadix = 0;//quantidade de listas VÁLIDAS da tabela
    int maiorChaveTamanho = 0;//tamanho da MAIOR CHAVE válida entre das listas

    for(int i = 0; i < hTabela->capacidadeTotal; i++){

        //seleciona a ENTRADA da Lista da POSIÇÃO 'i' da Tabela
        EntradaHASH *entradaH = &hTabela->listaDeAnagramas[i];

        /*verificar se tem no MÍNIMO 2 palavras por que uma lista de 1 palavra
        tem apenas a pórpra palavra ordenada como chave*/
        if(entradaH->chave != NULL && entradaH->palavrasLista->tamanho >= 2){

            //preencher os campos da Struct do RadixPortas com os dados da Tabela Hash
            vetorRadix[tamanhoVetorRadix].entradaTabela = entradaH;
            vetorRadix[tamanhoVetorRadix].tamanhoDaKey = strlen(entradaH->chave);

            //se achar uma chave da 'entradaH' MAIOR que a MAIOR CHAVE atualmente
            if(vetorRadix[tamanhoVetorRadix].tamanhoDaKey > tamanhoMaiorChave){
                //atualiza pro NOVO MAIOR tamanho de uma chave
                tamanhoMaiorChave = vetorRadix[tamanhoVetorRadix].tamanhoDaKey;
            }

            //AUMENTA o tamanho do vetor após cada inserção de uma entrada do tipo EntradaHASH
            tamanhoVetorRadix++;
        }
    }

    //chamar o RADIX SORT após preencher o 'vetorRadix'
    bool verificador = RadixSortSonGoku(vetorRadix, tamanhoVetorRadix, );

    if(verificador == false){
        
        if(tamanhoMaiorChave <= 1)
            printf("\n\t ERRO - Tabela de elemento unitário ou vazia...\n");
        else
            printf("\n\t ERRO - Não foi possível executar Radix Sort em Hash...\n");
        
        free(vetorRadix);
        return;
    }

    //IMPRESSÃO DAS CHAVES E DAS TABELAS
    for(int j = 0; j < tamanhoVetorRadix; j++){

        printf("%s:\t", vetorRadix[j].entradaTabela->chave);//chave da tabela na posição do vetorRadix
        listaImprimir(vetorRadix[j].entradaTabela->palavrasLista);
        printf("\n");
    }

    free(vetorRadix);
    return;
}

void HashLiberar(TabelaHASH *hTabela){
    
    if(!hTabela || !hTabela->listaDeAnagramas) return;//pra não percorrer vetor que não existe

    for(int i = 0; i < hTabela->capacidadeTotal; i++){//percorre a tabela liberando as listas de anagramas

        if(hTabela->listaDeAnagramas[i].chave != NULL){

            free(hTabela->listaDeAnagramas[i].chave);
            listaLiberar(hTabela->listaDeAnagramas[i].palavrasLista);//libera as CÉLULAS da lista de anagramas
        }
    }

    free(hTabela->listaDeAnagramas);//libera a MEMÓRIA alocada para a tabela hash
    hTabela->listaDeAnagramas = NULL;
    hTabela->capacidadeTotal = 0;
    hTabela->quantidade = 0;
}
