#include <stdio.h>
#include <string.h>
#include <ctype.h> // para usar o comando toupper
#include <windows.h> // possui uma função que permite o programa exibir letras com acentos

// Variáveis globais de tamanho para facilitar o trabalho
// pra matriz de itens e de capacidade
#define LINHAS 20
#define COLUNAS_ITENS_CAPACIDADE 30 // como é um vetor de strings, as colunas vão definir o tamanho máximo das palavras em cada linha
#define COLUNAS_DROPS 3 // matriz de conquistas no pdf. como é uma matriz de inteiros, pode usar um valor pequeno

// ==============================DECLARAÇÕES DE FUNÇÕES===============================
int cadastrarItem(char itens[LINHAS][COLUNAS_ITENS_CAPACIDADE], int capacidadeItens[LINHAS], int ativo[LINHAS], int indiceAtual){
    // INFORMAÇÕES DA FUNÇÃO - IMPORTANTE

    // A ideia dessa função é receber o índice externamente, porque o intuito da função é adicionar UM item por vez
    // por isso, a gente passa o índice como um parâmetro que é declarado e alterado na MAIN para que a gente sempre vá
    // adicionando um item no PRÓXIMO ÍNDICE a CADA EXECUÇÃO da função.
    
    // O intuito desse programa é relacionar matrizes, como se fossem tabelas de um banco de dados.
    // Então, a gente usa o MESMO ÍNDICE para todas as matrizes.
    // Supondo que o índice 0 da matriz "itens" receba o item "Espada Gpc" e o índice 0 do vetor 
    // "capacidadeItens" receba o valor 3. Isso significa que no fim a Espada Gpc vai ter capacidade máxima de 3.

    // O vetor "ativo" é um vetor composto por 1s e 0s. Como C é uma porcaria e não tem bool, a gente usa 1 e 0
    // como verdadeiro ou falso, respecivamente. Esse vetor vai ser importante futuramente quando a gente
    // for fazer a função de deletar um item. Deletar um item da matriz é meio perigoso, então o jeito mais prático 
    // de fazer isso é relacionando os itens com esse vetor de verdadeiro ou falso pra gente trocar o valor de 1 para 0
    // essencialmente desativando o item.
    
    
    int capacidade;
    char nomeItem[COLUNAS_ITENS_CAPACIDADE];
    
    // para verificar se o índice que vai ser recebido externamente está dentro do intervalo
    // como o índice será alterado DENTRO DA MAIN, é importante verificar isso
    // já que a ideia é justamente registrar um item por vez usando essa função
    if(indiceAtual < 0 || indiceAtual >= LINHAS){
        printf("Limite de itens atingido (%d).\n", LINHAS);
        printf("Retornando ao menu principal.\n");
        return 0; 
    }
    printf("------------------MENU DE CADASTRO-----------------\n");
    printf("Digite o nome do item a ser cadastrado:\n");
    // esse if verifica se nenhum erro na leitura ocorreu, como por exemplo:
    // o usuário digita números em vez de letras e fim de entrada (EOF)
    // ele também já realiza a leitura do valor digitado
    if(fgets(nomeItem, sizeof(nomeItem), stdin) == NULL){
        printf("Erro no cadastro.\n");
        return 0;
    }
    nomeItem[strcspn(nomeItem, "\n")] = '\0'; // troca enters pelo caractere nulo

    // Loop para deixar os caracteres todos maiúsculos
    for(int i = 0; nomeItem[i] != '\0'; i++){
        nomeItem[i] = (char)toupper((unsigned char)nomeItem[i]);
    }

    for(int i = 0; i < LINHAS; i++){
        if(ativo[i] == 1 && strcmp(itens[i], nomeItem) == 0){
            printf("O item '%s' já está cadastrado.\n", nomeItem);
            return 0;
        }
    }

    printf("Digite a capacidade máxima de %s no inventário: ", nomeItem);
    if (scanf("%d", &capacidade) != 1) {
        printf("Capacidade invalida.\n");
        while (getchar() != '\n'); // limpa buffer em caso de entrada invalida (tipo letras)
        return 0;
    }

    // para verificar se a capacidade é um valor maior ou igual a 1 
    // pois logicamente um limite não pode ser negativo ou nulo para o programa
    if(capacidade < 1){
        printf("Capacidade inválida.\n");
        printf("O limite para um item não pode ser zero ou negativo.\n");
        printf("Retornando ao menu principal.\n");
        
        while(getchar() != '\n'); // limpa o buffer de novo
        
        return 0;
    }

    while(getchar() != '\n'); // limpa o buffer mais uma vez

    // copia o nome do item para a matriz
    // aqui é usada a função "strncpy" em vez de "strcpy" para limitar o tamanho e garantir que o \0 fique salvo na matriz
    strncpy(itens[indiceAtual], nomeItem, COLUNAS_ITENS_CAPACIDADE - 1); 
    itens[indiceAtual][COLUNAS_ITENS_CAPACIDADE - 1] = '\0';

    capacidadeItens[indiceAtual] = capacidade; 
    ativo[indiceAtual] = 1;

    return 1;
}

// Função Mostra todos os itens
// Mostra somente o nome de cada item e a sua capacidade no inventário
void listarItens(char itens[LINHAS][COLUNAS_ITENS_CAPACIDADE],
                 int capacidadeItens[LINHAS],
                 int ativo[LINHAS],
                 int indiceAtual){

    printf("\n--------------- ITENS REGISTRADOS ---------------\n");

    int encontrou = 0;
    int sair;

    for(int i = 0; i < indiceAtual; i++){
        if(ativo[i] == 1){
            printf("Item: %s\n", itens[i]);
            printf("Capacidade máxima: %d\n", capacidadeItens[i]);  
            printf("-----------------------------------------------\n");
            encontrou = 1;
        }
    }

    if(encontrou == 0){
        printf("Não tem itens registrados.\n");
    }
    
    printf("\nPressione '0' para voltar para o menu principal: ");
    scanf("%d", &sair);
    printf("\n-----------------------------------------------\n");

    if(sair == 0){
        return;
    }
}

void consultarItem (char itens[LINHAS][COLUNAS_ITENS_CAPACIDADE], int capacidadeItens[LINHAS], int ativo[LINHAS]){
    char nomeItem[COLUNAS_ITENS_CAPACIDADE];
    int encontrou = 0;

    // Antes de exibir qualquer coisa na tela ele verifica se tem algum item ativo registrado
    for(int i = 0; i < LINHAS; i++){
        if(ativo[i] == 1){
            encontrou = 1;
        }
    }
    // Se nenhum item ativo for encontrado, o valor de "encontrado" vai continuar sendo 0
    // então ele cai nesse if embaixo e volta para o menu principal
    if(encontrou == 0){
        printf("Não tem itens registrados.\n");
        return;
    }

    printf("-----------------MENU DE CONSULTA-----------------\n");
    printf("Digite o nome do item a ser consultado:\n");

    if(fgets(nomeItem, sizeof(nomeItem), stdin) == NULL){
        printf("Erro de entrada.\n");
    }
    nomeItem[strcspn(nomeItem, "\n")] = '\0'; // troca enters pelo caractere nulo

    // Loop para deixar os caracteres todos maiúsculos
    for(int i = 0; nomeItem[i] != '\0'; i++){
        nomeItem[i] = (char)toupper((unsigned char)nomeItem[i]);
    }

    for(int i = 0; i < LINHAS; i++){
        if(ativo[i] == 1 && strcmp(itens[i], nomeItem) == 0){
            printf("Item: %s\n", nomeItem);
            printf("Capacidade: %d\n", capacidadeItens[i]);
            return;
        }
    }

    // essa parte só vai ser executada caso o for não encontre o item, pois tem um return dentro do for caso ele seja encontrado
    printf("'%s' não existe.\n", nomeItem);
    return;

}

void removerItem(char itens[LINHAS][COLUNAS_ITENS_CAPACIDADE], int capacidadeItens[LINHAS], int ativo[LINHAS]){
    char nomeItem[COLUNAS_ITENS_CAPACIDADE];
    int encontrou = 0;

    // Antes de exibir qualquer coisa na tela ele verifica se tem algum item ativo registrado
    for(int i = 0; i < LINHAS; i++){
        if(ativo[i] == 1){
            encontrou = 1;
        }
    }
    // Se nenhum item ativo for encontrado, o valor de "encontrado" vai continuar sendo 0
    // então ele cai nesse if embaixo e volta para o menu principal
    if(encontrou == 0){
        printf("Não tem itens registrados.\n");
        return;
    }

    printf("-----------------MENU DE REMOÇÃO------------------\n");
    printf("Digite o nome do item a ser removido:\n");

    if(fgets(nomeItem, sizeof(nomeItem), stdin) == NULL){
        printf("Erro de entrada.\n");
    }
    nomeItem[strcspn(nomeItem, "\n")] = '\0';

    for(int i = 0; nomeItem[i] != '\0'; i++){
        nomeItem[i] = (char)toupper((unsigned char)nomeItem[i]);
    }

    for(int i = 0; i < LINHAS; i++){
        if(ativo[i] == 1 && strcmp(itens[i], nomeItem) == 0){
            printf("'%s' foi removido com sucesso!\n", nomeItem);
            ativo[i] = 0;
            return;
        }
    }

    printf("'%s' não existe.\n", nomeItem);
    return;
}

//o tal do case 6
void listarCadastrosEspecificos(
    char itens[LINHAS][COLUNAS_ITENS_CAPACIDADE],
    int capacidadeItens[LINHAS],
    int matrizCadastroEspecifico[LINHAS][COLUNAS_DROPS],
    int ativo[LINHAS],
    int jogadaAtual
){
    int sair;
    int encontrou = 0;

    for(int i = 0; i < LINHAS; i++){
        if(ativo[i] == 1){
            encontrou = 1;
            break;
        }
    }

    if(encontrou == 0){
        printf("Não tem itens no inventário.\n");
        return;
    }

    printf("\n--------------- HISTORICO DE JOGADAS ---------------\n");

    if(jogadaAtual == 1){
        printf("Nenhuma jogada foi realizada ainda.\n");
        return;
    }

    printf("%-10s %-25s %-12s %-15s %-15s\n",
           "Jogada", "Item", "Capacidade", "Quant. Obtida", "Total do Item");

    printf("--------------------------------------------------------------------------\n");

    for(int i = 0; i < jogadaAtual - 1; i++){
        if(ativo[i] == 1){
            int idxItem = matrizCadastroEspecifico[i][1];
            int qtd = matrizCadastroEspecifico[i][2];
            int totalObtido = 0;
    
            for(int j = 0; j <= i; j++){
                if(matrizCadastroEspecifico[j][1] == idxItem){
                    totalObtido += matrizCadastroEspecifico[j][2];
                }
            }
    
            printf("%-10d %-25s %-12d %-15d %-15d\n",
                   matrizCadastroEspecifico[i][0],
                   itens[idxItem],
                   capacidadeItens[idxItem],
                   qtd,
                   totalObtido);
        }
    }

    printf("\nPressione '0' para voltar para o menu principal: ");
    scanf("%d", &sair);
    printf("\n-----------------------------------------------\n");

    if(sair == 0){
        return;
    }

    printf("--------------------------------------------------------------------------\n");
}

// Ela é um int assim como a cadastrar
int cadastroEspecifico(char itens[LINHAS][COLUNAS_ITENS_CAPACIDADE], int capacidadeItens[LINHAS], 
    int ativo[LINHAS], int matrizCadastroEspecifico[LINHAS][COLUNAS_DROPS], int jogadaAtual, int *indiceObtido){
    
    char nomeItem[COLUNAS_ITENS_CAPACIDADE]; // variável apenas para procurar o item desejado
    int indiceItem = -1; // índice do item digitado, esse valor que entra na matriz
    int quantidadeObtida;
    int encontrou = 0;
    if(jogadaAtual > LINHAS){
    printf("Limite de %d jogadas atingido.\n", LINHAS);
    return 0;
}
    // Antes de exibir qualquer coisa na tela ele verifica se tem algum item ativo registrado
    for(int i = 0; i < LINHAS; i++){
        if(ativo[i] == 1){
            encontrou = 1;
            break;
        }
    }
    
    // Se nenhum item ativo for encontrado, o valor de "encontrado" vai continuar sendo 0
    // então ele cai nesse if embaixo e volta para o menu principal
    if(encontrou == 0){
        printf("Não tem itens registrados.\n");
        return 0;
    }

    printf("----------------MENU DE INVENTÁRIO----------------\n");
    printf("Digite o nome do item a ser obtido: ");
    // leitura do nome do item
    if(fgets(nomeItem, sizeof(nomeItem), stdin) == NULL){
        printf("Erro no cadastro.\n");
        return 0;
    }

    nomeItem[strcspn(nomeItem, "\n")] = '\0'; // troca enters pelo caractere nulo

    // Loop para deixar os caracteres todos maiúsculos
    for(int i = 0; nomeItem[i] != '\0'; i++){
        nomeItem[i] = (char)toupper((unsigned char)nomeItem[i]);
    }

    // Percorre a lista de itens e compara o nome digitado
    // com o nome na matriz. Se o item informado estiver na matriz, ele vai pegar o índice dele
    for(int i = 0; i < LINHAS; i++){
        if(ativo[i] == 1 && strcmp(itens[i], nomeItem) == 0){
            indiceItem = i;
            break;
        }
    }

    if(indiceItem == -1){
        printf("O item '%s' não existe.\n", nomeItem);
        return 0;
    }

    // Soma quantas vezes o item em questão já foi obtido
    int totalJaObtido = 0;
    for(int i = 0; i < jogadaAtual - 1; i++){
        if(matrizCadastroEspecifico[i][1] == indiceItem){
            totalJaObtido += matrizCadastroEspecifico[i][2];
        }
    }

    int restante = capacidadeItens[indiceItem] - totalJaObtido;
    if(restante <= 0){
        printf("Você já atingiu a capacidade máxima (%d) de '%s'.\n", capacidadeItens[indiceItem], nomeItem);
         return 0;
    }

    printf("Total já obtido de '%s': %d/%d (restante permitido: %d).\n",nomeItem, totalJaObtido, capacidadeItens[indiceItem], restante);
    printf("Digite quantos(as) '%s' você deseja conseguir: ", nomeItem);

    if(scanf("%d", &quantidadeObtida) != 1){
        printf("Quantidade inválida.\n");
        while (getchar() != '\n');
        return 0;
    }

    while(quantidadeObtida <= 0 || quantidadeObtida > restante){
        printf("Valor inválido. Digite um valor entre 1 e %d para '%s': ",
               restante, nomeItem);
        if (scanf("%d", &quantidadeObtida) != 1) {
            printf("Quantidade inválida.\n");
            while (getchar() != '\n');
            return 0;
        }
    }
    
    while (getchar() != '\n');

    // Definição da matriz
    matrizCadastroEspecifico[jogadaAtual - 1][0] = jogadaAtual;
    matrizCadastroEspecifico[jogadaAtual - 1][1] = indiceItem;
    matrizCadastroEspecifico[jogadaAtual - 1][2] = quantidadeObtida;

    if (indiceObtido != NULL) {
        *indiceObtido = indiceItem;
    }

    return 1;
}
// ===================================================================================

int main(){
    SetConsoleOutputCP(65001); // função que permite os acentos no código
    
    // DECLARAÇÕES DAS VARIÁVEIS PARA CADASTRO DE ITENS
    char itens[LINHAS][COLUNAS_ITENS_CAPACIDADE] = {0};
    int capacidadeItens[LINHAS] = {0};
    int ativo[LINHAS] = {0};
    int matrizCadastroEspecifico[LINHAS][COLUNAS_DROPS] = {0};
    int jogadaAtual = 1;
    int indiceAtual = 0;
    
    while (1){
        int comando;

        // Menu do programa
        printf("------------------MENU PRINCIPAL------------------\n");
        printf("==================================================\n");
        printf("| Registrar um item: ....................... (1) |\n");
        printf("| Listar itens registrados: ................ (2) |\n");
        printf("| Consultar um item: ....................... (3) |\n");
        printf("| Remover um item: ......................... (4) |\n");
        printf("| Obter um item: ........................... (5) |\n");
        printf("| Mostrar inventário: ...................... (6) |\n");
        printf("| Encerrar o programa: ..................... (7) |\n");
        printf("==================================================\n");
        
        printf("Digite o comando: ");
        if (scanf("%d", &comando) != 1) {
            printf("Entrada invalida.\n");
            while (getchar() != '\n');
            continue;
        }
        while (getchar() != '\n'); // descarta o '\n' deixado pelo enter do scanf
        
        switch(comando){
            case 1:
                if (cadastrarItem(itens, capacidadeItens, ativo, indiceAtual)) {
                    printf("\nItem '%s' cadastrado com sucesso!\n", itens[indiceAtual]);
                    indiceAtual++;
                }
                printf("Retornando ao menu principal...\n");
                Sleep(1500);
                break;
            case 2:
                listarItens(itens, capacidadeItens, ativo, indiceAtual);
                printf("Retornando ao menu principal...\n");
                Sleep(1000);
                break;
            case 3:
                consultarItem(itens, capacidadeItens, ativo);
                printf("Retornando ao menu principal...\n");
                Sleep(3000);
                break;
            case 4:
                removerItem(itens, capacidadeItens, ativo);
                printf("Retornando ao menu principal...\n");
                Sleep(1000);
                break;
            case 5:
                int indiceObtido = -1;

                if(cadastroEspecifico(itens, capacidadeItens, ativo,
                matrizCadastroEspecifico, jogadaAtual, &indiceObtido)){
                printf("\nItem '%s' obtido com sucesso!\n", itens[indiceObtido]);
                jogadaAtual++;
                }
                printf("Retornando ao menu principal...\n");
                Sleep(1500);
                break;
            case 6:
                listarCadastrosEspecificos(
                itens,
                capacidadeItens,
                matrizCadastroEspecifico,
                ativo,
                jogadaAtual
                );
                printf("Retornando ao menu principal...\n");
                Sleep(2000);
                break;
            case 7: 
                char confirmarSaida;

                printf("Tem certeza que deseja encerrar o programa, seus dados não serão salvos (S/N): ");
                scanf(" %c", &confirmarSaida);

                if(confirmarSaida == 'S' || confirmarSaida == 's'){
                    return 0;
                }else{
                    break;
                }

            default:
                printf("Comando inválido, digite um comando válido.\n");
                Sleep(1500);
                break;
        }
    }
}