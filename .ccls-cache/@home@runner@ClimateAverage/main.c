#include <stdlib.h>
#include <stdio.h>

/*
 * Função para leitura de um arquivo de temperaturas. Espera-se que cada
 * linha do arquivo contenha uma temperatura por linha em formato de ponto
 * flutuante. O returno da função será um inteiro com o número de entradas
 * de temperatura lidas do arquivo. O parâmetro "temp_vector" é uma
 * referência para um array de floats dinamicamente alocado onde serão
 * armazenadas as leituras obtidas do arquivo. O parâmetro "nome_arq" é
 * uma string que contém o nome do arquivo que será lido pela função.
 */
int ler_arquivo_temps(float **temp_vector, char *nome_arq)
{
    FILE *arq_ref;
    int i, count = 0;
    float *res = (float*) malloc(sizeof(float));
    char line_read[20];
    arq_ref = fopen(nome_arq, "r");
    while(fgets(line_read, 20, arq_ref))
    {
        float aux_val = atof(line_read);
        count++;
        res = (float*) realloc(res, sizeof(float)*count);
        res[count-1] = aux_val;
    }
    fclose(arq_ref);
    *temp_vector = res;
    return count;
}

/*
 * Função principal que fará a leitura dos doze arquivos de temperatura,
 * cada um contendo as leituras referentes a um dos meses do ano. Para
 * cada mês, o programa invoca a função de leitura do arquivo. Em seguida,
 * realiza o cálculo da média mensal de temperatura e a imprime.
 */
int main()
{
    char *arquivos_temp[] = {"01.txt", "02.txt", "03.txt", "04.txt", "05.txt", "06.txt", "07.txt", "08.txt", "09.txt", "10.txt", "11.txt", "12.txt"};
    int arquivos_temp_quant = 12;
    int i, ai, count;
    float sum, avg, *temps;
    for (ai=0; ai<arquivos_temp_quant; ai++)
    {
        count = ler_arquivo_temps(&temps, arquivos_temp[ai]);
        sum = 0;
        for (i=0; i<count; i++)
        {
            sum += temps[i];
        }
        avg = sum / count;
        printf("%d -> %.1f\n", ai+1, avg);
    }
    return 0;
}