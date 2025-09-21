#include "processo.h"
#include <stdio.h>

int main(int argc, char **argv) {
    const char *csv = (argc > 1) ? argv[1] : "csv/TJDFT_filtrado.csv";
    const char *id_busca = (argc > 2) ? argv[2] : NULL;
    const char *saida_csv = (argc > 3) ? argv[3] : "processos_julgados_meta1.csv";

    VetorProcessos v = carregar_csv(csv);
    if (v.n == 0) {
        printf("Falha ao carregar CSV: %s\n", csv);
        return 1;
    }

    
    printf("1) Numero de processos: %zu\n", f1_num_processos(&v));

    
    if (id_busca) {
        const char *oj = f2_id_ultimo_oj_por_id(&v, id_busca);
        printf("2) id_ultimo_oj(%s): %s\n", id_busca, oj ? oj : "(nao encontrado)");
    } else {
        printf("2) id_ultimo_oj: informe um id_processo como 2o argumento para testar.\n");
    }

    
    const char *mais_antigo = f3_id_processo_dt_recebimento_mais_antigo(&v);
    printf("3) id_processo com dt_recebimento mais antigo: %s\n",
           mais_antigo ? mais_antigo : "(nao encontrado)");

    
    printf("4) Violencia domestica: %zu\n", f4_qtd_violencia_domestica(&v));
    printf("5) Feminicidio: %zu\n", f5_qtd_feminicidio(&v));
    printf("6) Ambiental: %zu\n", f6_qtd_ambiental(&v));
    printf("7) Quilombolas: %zu\n", f7_qtd_quilombolas(&v));
    printf("8) Indigenas: %zu\n", f8_qtd_indigenas(&v));
    printf("9) Infancia/juventude: %zu\n", f9_qtd_infancia_juventude(&v));

    
    long dias_exemplo = -1;
    const char *id_exemplo = NULL;
    for (size_t i = 0; i < v.n; i++) {
        long d = f10_dias_entre(&v.itens[i]);
        if (d >= 0) { dias_exemplo = d; id_exemplo = v.itens[i].id_processo; break; }
    }
    if (dias_exemplo >= 0)
        printf("10) %s: %ld dias entre recebimento e resolucao\n", id_exemplo, dias_exemplo);
    else
        printf("10) Nenhum processo com ambas as datas para calcular dias.\n");

    
    double meta = f11_percentual_meta1(&v);
    printf("11) Cumprimento Meta 1: %.2f%%\n", meta);

    
    int r = f12_csv_processos_julgados_meta1(&v, saida_csv);
    printf("12) CSV julgados Meta 1: %s (%s)\n",
           (r == 0 ? "OK" : "ERRO"),
           (r == 0 ? saida_csv : "-"));

    liberar(&v);
    return 0;
}
