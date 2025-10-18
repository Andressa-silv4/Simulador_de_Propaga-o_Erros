# Cria a pasta do projeto
mkdir simulador_erros.c
cd simulador_erros.c

# Cria o arquivo com o código
echo '#include <stdio.h>
#include <math.h>
#include <string.h>

// Funções
double ajustarPrecisao(double valor, int n, char metodo[]) {
    if (valor == 0.0) return 0.0;
    int expoente = floor(log10(fabs(valor)));
    double mantissa = valor / pow(10, expoente);
    double fator = pow(10, n - 1);
    if (strcmp(metodo, "truncamento") == 0) {
        mantissa = trunc(mantissa * fator) / fator;
    } else if (strcmp(metodo, "arredondamento") == 0) {
        mantissa = round(mantissa * fator) / fator;
    }
    return mantissa * pow(10, expoente);
}

double erroAbsoluto(double exato, double aprox) {
    return fabs(exato - aprox);
}

double erroRelativo(double exato, double aprox) {
    if (aprox == 0) return 0;
    return fabs(exato - aprox) / fabs(aprox);
}

int main() {
    double x, y;
    int n;
    char operacao;
    double valorExato, resTrunc, resArr;
    double x_trunc, y_trunc, x_arr, y_arr;

    printf("SIMULADOR DE PROPAGACAO DE ERROS NUMERICOS\\n\\n");

    printf("Digite o valor de x: ");
    scanf("%lf", &x);
    printf("Digite o valor de y: ");
    scanf("%lf", &y);
    printf("Digite a operacao (+, -, *, /): ");
    scanf(" %c", &operacao);
    printf("Digite o numero de digitos significativos: ");
    scanf("%d", &n);

    switch (operacao) {
        case '+': valorExato = x + y; break;
        case '-': valorExato = x - y; break;
        case '*': valorExato = x * y; break;
        case '/':
            if (y == 0) {
                printf("\\nErro: divisao por zero!\\n");
                return 1;
            }
            valorExato = x / y;
            break;
        default:
            printf("\\nOperacao invalida!\\n");
            return 1;
    }

    x_trunc = ajustarPrecisao(x, n, "truncamento");
    y_trunc = ajustarPrecisao(y, n, "truncamento");
    x_arr   = ajustarPrecisao(x, n, "arredondamento");
    y_arr   = ajustarPrecisao(y, n, "arredondamento");

    switch (operacao) {
        case '+': 
            resTrunc = x_trunc + y_trunc;
            resArr   = x_arr + y_arr;
            break;
        case '-':
            resTrunc = x_trunc - y_trunc;
            resArr   = x_arr - y_arr;
            break;
        case '*':
            resTrunc = x_trunc * y_trunc;
            resArr   = x_arr * y_arr;
            break;
        case '/':
            if (y_trunc == 0 || y_arr == 0) {
                printf("\\nErro: divisao por zero apos aproximacao!\\n");
                return 1;
            }
            resTrunc = x_trunc / y_trunc;
            resArr   = x_arr / y_arr;
            break;
    }

    printf("\\n\\nRESULTADOS DA OPERACAO %c\\n", operacao);
    printf("Digitos significativos: %d\\n", n);

    printf("\\n VALOR EXATO \\n");
    printf("Valor Exato = %.10lf\\n", valorExato);

    printf("\\n Metodo: TRUNCAMENTO \\n");
    printf("x_aprox = %.10lf\\n", x_trunc);
    printf("y_aprox = %.10lf\\n", y_trunc);
    printf("Resultado Aprox = %.10lf\\n", resTrunc);
    printf("Erro Absoluto   = %.10lf\\n", erroAbsoluto(valorExato, resTrunc));
    printf("Erro Relativo   = %.10lf\\n", erroRelativo(valorExato, resTrunc));

    printf("\\n Metodo: ARREDONDAMENTO \\n");
    printf("x_aprox = %.10lf\\n", x_arr);
    printf("y_aprox = %.10lf\\n", y_arr);
    printf("Resultado Aprox = %.10lf\\n", resArr);
    printf("Erro Absoluto   = %.10lf\\n", erroAbsoluto(valorExato, resArr));
    printf("Erro Relativo   = %.10lf\\n", erroRelativo(valorExato, resArr));

    return 0;
}' > simulador_erros.c

# Inicializa o repositório
git init
git add simulador_erros.c
git commit -m "Adiciona simulador de propagação de erros"

# Conecta ao seu repositório do GitHub
git branch -M main
git remote add origin https://github.com/Andressa-silv4/simulador_erros.c.git
git push -u origin main
