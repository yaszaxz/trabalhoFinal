#include <stdio.h>
#include <windows.h> // possui uma função que permite o programa exibir letras com acentos


void exibirAjuda(){
    int opcao; // variável para receber a opção desejada no menu de ajuda
    printf("------------------MENU DE AJUDA-------------------\n");
    printf("Com o que você precisa de ajuda?\n");
    printf("==================================================\n");
    printf("| Comando 'Registrar um item': ............. (1) |\n");
    printf("| Comando 'Consultar um item': ............. (2) |\n");
    printf("| Comando 'Remover um item': ............... (3) |\n");
    printf("| Encerrar ajuda: .......................... (4) |\n"); 
    printf("==================================================\n");
    
    while (1){     
        printf("Digite um comando: ");
        scanf("%d", &opcao);
        printf("\n");
    
        switch(opcao){
            case 1:
                printf("O comando 'Registrar um item' irá solicitar que você nomeie um item e informe o limite dele para o inventário.\n");
                printf("Importante ressaltar que esse comando NÃO adiciona o item ao inventário, ele apenas o guarda na memória do jogo.\n\n");
    
                break;
            case 2:
                printf("O comando 'Consultar um item' irá solicitar o nome de um item e vai exibir na tela os dados dele (nome e capacidade).\n\n");
                
                break;
            case 3:
                printf("O comando 'Remover um item' irá solicitar o nome de um item e irá removê-lo da memória.\n\n");
                break;
            case 4:
                return;
            default:
                printf("Opção inválida, digite novamente.\n");
                break;
        }
    }


}

int main(){
    SetConsoleOutputCP(65001); // função que permite os acentos no código

    while (1){
        int comando;

        // Menu do programa
        printf("------------------MENU PRINCIPAL------------------\n");
        printf("Escolha um comando:\n");
        printf("==================================================\n");
        printf("| Registrar um item: ....................... (1) |\n");
        printf("| Listar itens registrados: ................ (2) |\n");
        printf("| Consultar um item: ....................... (3) |\n");
        printf("| Remover um item: ......................... (4) |\n");
        printf("| Obter um item: ........................... (5) |\n");
        printf("| Listar todos os itens obtidos: ........... (6) |\n");
        printf("| Ajuda: ................................... (7) |\n");
        printf("| Encerrar o programa: ..................... (8) |\n");
        printf("==================================================\n");
        
        printf("Digite o comando: ");
        scanf("%d", &comando);
        
        switch(comando){
            case 7:
                exibirAjuda();
                break;
            case 8:
                char confirmarSaida;
                printf("Tem certeza que deseja encerrar o programa (S/N): ");
                scanf(" %c", &confirmarSaida);

                if(confirmarSaida == ('S') || confirmarSaida == ('s')){
                    return 0;
                }else{
                    break;
                }
        }
    }
}