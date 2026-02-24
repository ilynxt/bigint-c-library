#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VAL 1000

typedef struct
{
    int vals[MAX_VAL]; // Le stockeur de valeur
    int len;           // Nombre de chiffres
} LargeInt;

// Initialise LargeInt
void ResetInt(LargeInt *num)
{
    num->len = 0;
    memset(num->vals, 0, sizeof(num->vals)); // Remplit l'entièreté du tableau de 0
}

// Affiche un LargeInt
void printInt(const LargeInt *num)
{
    if (num->len == 0)
    {
        printf("0\n");
        return;
    }
    for (int i = num->len - 1; i >= 0; i--)
    {
        printf("%d", num->vals[i]);
    }
    printf("\n");
}

// Effectue une addition entre deux chiffres
void combineLargeInt(const LargeInt *x, const LargeInt *y, LargeInt *result)
{
    ResetInt(result);                                 // Initialise le résultat à zéro
    int carry = 0;                                    // Variable pour stocker la retenue
    int maxLen = (x->len > y->len) ? x->len : y->len; // Longueur maximale des deux nombres

    for (int i = 0; i < maxLen || carry; i++)
    {
        int sum = carry + (i < x->len ? x->vals[i] : 0) + (i < y->len ? y->vals[i] : 0); // Fait une somme
        result->vals[result->len++] = sum % 10;                                          // Stocke le chiffre des unités (0,1,2,3,4,5,6,7,8,9)
        carry = sum / 10;                                                                // Calculer la retenue
    }
}

// Multiplication naïve de deux LargeInt
void multiplyLargeInt(const LargeInt *x, const LargeInt *y, LargeInt *result)
{
    ResetInt(result); // Initialise le résultat à zéro
    LargeInt temp;

    for (int i = 0; i < y->len; i++)
    {
        ResetInt(&temp); // Initialise le LargeInt temporaire
        int carry = 0;   // Variable pour stocker et initialise à 0

        for (int j = 0; j < x->len || carry; j++)
        {
            int product = carry + (j < x->len ? y->vals[i] * x->vals[j] : 0);
            temp.vals[i + j] = product % 10; // Stocke la valeur
            carry = product / 10;
        }
        temp.len = i + x->len + (carry ? 1 : 0); // Ajuste la longueur temp.len
        if (carry)
            temp.vals[temp.len - 1] = carry;

        combineLargeInt(result, &temp, result);
    }
    // Ajuste la longueur du résultat final pour enlever les zéros non significatifs
    while (result->len > 1 && result->vals[result->len - 1] == 0)
    {
        result->len--;
    }
}

// Construit un LargeInt à partir d'une chaîne
void buildLargeInt(LargeInt *num, const char *str)
{
    num->len = strlen(str); // Donne la longueur de LargeInt
    for (int i = 0; i < num->len; i++)
    {
        num->vals[i] = str[num->len - i - 1] - '0';
    }
}

int main()
{
    LargeInt x, y, result;
    buildLargeInt(&x, "1234");
    buildLargeInt(&y, "5678");
    multiplyLargeInt(&x, &y, &result); // Fait une multiplication de x et y
    printf("Le resultat est donc ");
    printInt(&result); // Affiche le résultat
    return 0;
}
