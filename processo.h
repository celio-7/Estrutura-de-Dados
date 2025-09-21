#ifndef PROCESSO_H
#define PROCESSO_H

#include <time.h>
#include <stdbool.h>
#include <stddef.h>

typedef struct
{
    char id_processo[64];
    char numero_sigilo[64];
    char sigla_grau[8];
    char procedimento[64];
    char ramo_justica[8];
    char sigla_tribunal[16];
    int  id_tribunal;
    int  recurso;             
    char id_ultimo_oj[64];
    struct tm dt_recebimento;
    char id_ultima_classe[64];
    int flag_violencia_domestica;
    int flag_feminicidio;
    int flag_ambiental;
    int flag_quilombolas;
    int flag_indigenas;
    int flag_infancia;
    char decisao[64];
    struct tm dt_resolvido;

    long casonovom1;
    long prisentm1;
    long baixam1;
    long decisaom1;
    long minpubm1;
    long julgadom1;
    long desmembradom1;
    long suspm1;  
}Processo;

typedef struct {
    Processo *itens;
    size_t  n;
}VetorProcessos;

VetorProcessos carregar_csv(const char *path);
void liberar(VetorProcessos *v);

size_t f1_num_processos(const VetorProcessos *v);
const char* f2_id_ultimo_oj_por_id(const VetorProcessos *v,const char *id_proc);
const char* f3_id_processo_dt_recebimento_mais_antigo(const VetorProcessos *v);
size_t f4_qtd_violencia_domestica(const VetorProcessos *v);
size_t f5_qtd_feminicidio(const VetorProcessos *v);
size_t f6_qtd_ambiental(const VetorProcessos *v);
size_t f7_qtd_quilombolas(const VetorProcessos *v);
size_t f8_qtd_indigenas(const VetorProcessos *v);
size_t f9_qtd_infancia_juventude(const VetorProcessos *v);
long f10_dias_entre(const Processo *p);
double f11_percentual_meta1(const VetorProcessos *v);
int f12_csv_processos_julgados_meta1(const VetorProcessos *v, const char *saida);

#endif