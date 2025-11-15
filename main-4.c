#include <stdio.h>
#include <stdlib.h>

int main() {
    int opcao;
    char nome[50];
    float horasExtrasDia;
    int dia, mes, ano;

    float totalHoras = 0;
    float totalPago = 0;

    FILE *arquivo;

    while (1) {
        printf("\nSISTEMA DE HORAS EXTRAS\n");
        printf("1 - Registrar horas extras do dia\n");
        printf("2 - Calcular horas extras do mes\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        if (opcao == 1) {

            arquivo = fopen("horas_extras.txt", "a"); 
            if (!arquivo) {
                printf("ERRO ao abrir arquivo!\n");
                return 0;
            }

            printf("\nDigite seu nome: ");
            scanf("%s", nome);

            printf("Horas extras feitas hoje (1 ou 2): ");
            scanf("%f", &horasExtrasDia);

            if (horasExtrasDia != 1 && horasExtrasDia != 2) {
                printf("Erro! Apenas 1h ou 2h permitidas.\n");
                fclose(arquivo);
                continue;
            }

            printf("Dia (DD): ");
            scanf("%d", &dia);
            printf("Mes (MM): ");
            scanf("%d", &mes);
            printf("Ano (AAAA): ");
            scanf("%d", &ano);

        
            fprintf(arquivo, "%s %.1f %02d %02d %04d\n",
                    nome, horasExtrasDia, dia, mes, ano);

            fclose(arquivo);

            printf("Registro salvo com sucesso!\n");
        }

    
        else if (opcao == 2) {

            arquivo = fopen("horas_extras.txt", "r");
            if (!arquivo) {
                printf("Nenhum registro encontrado!\n");
                continue;
            }

            totalHoras = 0;
            totalPago = 0;

            char nomeArquivo[50];
            float horasLidas;
            int d, m, a;

            
            while (fscanf(arquivo, "%s %f %d %d %d",
                          nomeArquivo, &horasLidas, &d, &m, &a) != EOF) {

                totalHoras += horasLidas;

                if (horasLidas == 1)
                    totalPago += 42;
                else if (horasLidas == 2)
                    totalPago += 84;
            }

            fclose(arquivo);

            printf("\nFECHAMENTO DO MES\n");
            printf("Total de horas extras feitas: %.1f\n", totalHoras);
            printf("Valor total a receber: R$ %.2f\n", totalPago);
        }

        else {
            printf("Opcao invalida!\n");
        }
    }

    return 0;
}
