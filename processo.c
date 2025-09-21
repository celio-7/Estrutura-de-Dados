#include "processo.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>



static long parse_long(const char *s) {
    if (!s || !*s) return 0;
    return strtol(s, NULL, 10);
}

static int parse_data(const char *s, struct tm *out) {
    if (!out) return 0;
    if (!s || !*s) { memset(out, 0, sizeof(*out)); return 0; }
    int y, m, d;
    if (sscanf(s, "%d-%d-%d", &y, &m, &d) == 3) {
        memset(out, 0, sizeof(*out));
        out->tm_year = y - 1900;
        out->tm_mon  = m - 1;
        out->tm_mday = d;
        return 1;
    }
    memset(out, 0, sizeof(*out));
    return 0;
}

static time_t tm_to_time(struct tm t) {
    if (t.tm_year == 0 && t.tm_mon == 0 && t.tm_mday == 0) return (time_t)0;
    t.tm_hour = 12; t.tm_min = 0; t.tm_sec = 0; 
    return mktime(&t);
}



VetorProcessos carregar_csv(const char *path) {
    VetorProcessos v = {0};
    if (!path) return v;

    FILE *f = fopen(path, "r");
    if (!f) {
        fprintf(stderr, "Erro ao abrir CSV: %s\n", path);
        return v;
    }

    char linha[8192];

    if (!fgets(linha, sizeof(linha), f)) {
        fclose(f);
        return v;
    }

    size_t cap = 1024;
    v.itens = (Processo*)malloc(cap * sizeof(Processo));
    if (!v.itens) { fclose(f); return (VetorProcessos){0}; }
    v.n = 0;

    while (fgets(linha, sizeof(linha), f)) {
        if (v.n == cap) {
            cap *= 2;
            Processo *novo = (Processo*)realloc(v.itens, cap * sizeof(Processo));
            if (!novo) { 
                fprintf(stderr, "Memória insuficiente ao ler CSV.\n");
                break;
            }
            v.itens = novo;
        }

        Processo *p = &v.itens[v.n];
        memset(p, 0, sizeof(*p));

        
        char *ctx = NULL;
        char *tok = strtok_r(linha, ";\r\n", &ctx);
        int col = 0;
        const int MAXC = 64; 
        char *cols[MAXC];
        while (tok && col < MAXC) {
            cols[col++] = tok;
            tok = strtok_r(NULL, ";\r\n", &ctx);
        }

        if (col >= 27) {
        
            strncpy(p->id_processo,      cols[0],  sizeof(p->id_processo)-1);
            strncpy(p->numero_sigilo,    cols[1],  sizeof(p->numero_sigilo)-1);
            strncpy(p->sigla_grau,       cols[2],  sizeof(p->sigla_grau)-1);
            strncpy(p->procedimento,     cols[3],  sizeof(p->procedimento)-1);
            strncpy(p->ramo_justica,     cols[4],  sizeof(p->ramo_justica)-1);
            strncpy(p->sigla_tribunal,   cols[5],  sizeof(p->sigla_tribunal)-1);
            p->id_tribunal = (int)parse_long(cols[6]);
            p->recurso     = (int)parse_long(cols[7]);
            strncpy(p->id_ultimo_oj,     cols[8],  sizeof(p->id_ultimo_oj)-1);
            parse_data(cols[9],  &p->dt_recebimento);
            strncpy(p->id_ultima_classe, cols[10], sizeof(p->id_ultima_classe)-1);
            p->flag_violencia_domestica = (int)parse_long(cols[11]);
            p->flag_feminicidio         = (int)parse_long(cols[12]);
            p->flag_ambiental           = (int)parse_long(cols[13]);
            p->flag_quilombolas         = (int)parse_long(cols[14]);
            p->flag_indigenas           = (int)parse_long(cols[15]);
            p->flag_infancia            = (int)parse_long(cols[16]);
            strncpy(p->decisao,          cols[17], sizeof(p->decisao)-1);
            parse_data(cols[18], &p->dt_resolvido);

            
            p->casonovom1      = parse_long(cols[19]);
            p->prisentm1       = parse_long(cols[20]);
            p->baixam1         = parse_long(cols[21]);
            p->decisaom1       = parse_long(cols[22]);
            p->minpubm1        = parse_long(cols[23]);
            p->julgadom1       = parse_long(cols[24]);
            p->desmembradom1   = parse_long(cols[25]);
            p->suspm1          = parse_long(cols[26]);

            v.n++;
        }
        
    }

    fclose(f);
    return v;
}

void liberar(VetorProcessos *v) {
    if (!v) return;
    free(v->itens);
    v->itens = NULL;
    v->n = 0;
}


size_t f1_num_processos(const VetorProcessos *v) {
    return (v ? v->n : 0);
}

const char* f2_id_ultimo_oj_por_id(const VetorProcessos *v, const char *id_proc) {
    if (!v || !id_proc) return NULL;
    for (size_t i = 0; i < v->n; i++) {
        if (strcmp(v->itens[i].id_processo, id_proc) == 0) {
            return v->itens[i].id_ultimo_oj;
        }
    }
    return NULL;
}

const char* f3_id_processo_dt_recebimento_mais_antigo(const VetorProcessos *v) {
    if (!v || v->n == 0) return NULL;
    size_t idx = (size_t)-1;
    time_t menor = (time_t)0;

    for (size_t i = 0; i < v->n; i++) {
        time_t t = tm_to_time(v->itens[i].dt_recebimento);
        if (t == 0) continue; 
        if (idx == (size_t)-1 || t < menor) {
            menor = t;
            idx = i;
        }
    }
    return (idx == (size_t)-1) ? NULL : v->itens[idx].id_processo;
}

size_t f4_qtd_violencia_domestica(const VetorProcessos *v) {
    if (!v) return 0;
    size_t c = 0;
    for (size_t i = 0; i < v->n; i++)
        if (v->itens[i].flag_violencia_domestica) c++;
    return c;
}

size_t f5_qtd_feminicidio(const VetorProcessos *v) {
    if (!v) return 0;
    size_t c = 0;
    for (size_t i = 0; i < v->n; i++)
        if (v->itens[i].flag_feminicidio) c++;
    return c;
}

size_t f6_qtd_ambiental(const VetorProcessos *v) {
    if (!v) return 0;
    size_t c = 0;
    for (size_t i = 0; i < v->n; i++)
        if (v->itens[i].flag_ambiental) c++;
    return c;
}

size_t f7_qtd_quilombolas(const VetorProcessos *v) {
    if (!v) return 0;
    size_t c = 0;
    for (size_t i = 0; i < v->n; i++)
        if (v->itens[i].flag_quilombolas) c++;
    return c;
}

size_t f8_qtd_indigenas(const VetorProcessos *v) {
    if (!v) return 0;
    size_t c = 0;
    for (size_t i = 0; i < v->n; i++)
        if (v->itens[i].flag_indigenas) c++;
    return c;
}

size_t f9_qtd_infancia_juventude(const VetorProcessos *v) {
    if (!v) return 0;
    size_t c = 0;
    for (size_t i = 0; i < v->n; i++)
        if (v->itens[i].flag_infancia) c++;
    return c;
}

long f10_dias_entre(const Processo *p) {
    if (!p) return -1;
    time_t a = tm_to_time(p->dt_recebimento);
    time_t b = tm_to_time(p->dt_resolvido);
    if (a == 0 || b == 0) return -1;
    double diff = difftime(b, a) / (60.0 * 60.0 * 24.0);
    if (diff >= 0) return (long)(diff + 0.5); 
    else           return (long)(diff - 0.5);
}

double f11_percentual_meta1(const VetorProcessos *v) {
    if (!v || v->n == 0) return 0.0;

    long long novos = 0, desmem = 0, susp = 0, julg = 0;
    for (size_t i = 0; i < v->n; i++) {
        novos += v->itens[i].casonovom1;
        desmem += v->itens[i].desmembradom1;
        susp  += v->itens[i].suspm1;
        julg  += v->itens[i].julgadom1;
    }

    long long denom = novos + desmem - susp;
    if (denom <= 0) return 0.0; 

    return (double)julg / (double)denom * 100.0;
}

int f12_csv_processos_julgados_meta1(const VetorProcessos *v, const char *saida) {
    if (!v || !saida) return -1;
    FILE *f = fopen(saida, "w");
    if (!f) return -2;

    fprintf(f, "id_processo;id_ultimo_oj;dt_recebimento;dt_resolvido;julgadom1\n");

    for (size_t i = 0; i < v->n; i++) {
        const Processo *p = &v->itens[i];
        if (p->julgadom1 > 0) {
           char dr[16] = "", ds[16] = "";  // 16 por folga

if (p->dt_recebimento.tm_year) {
    struct tm tr = p->dt_recebimento;
    if (strftime(dr, sizeof dr, "%Y-%m-%d", &tr) == 0) dr[0] = '\0';
}

if (p->dt_resolvido.tm_year) {
    struct tm ts = p->dt_resolvido;
    if (strftime(ds, sizeof ds, "%Y-%m-%d", &ts) == 0) ds[0] = '\0';
}

            fprintf(f, "%s;%s;%s;%s;%ld\n",
                    p->id_processo, p->id_ultimo_oj, dr, ds, p->julgadom1);
        }
    }

    fclose(f);
    return 0;
}
