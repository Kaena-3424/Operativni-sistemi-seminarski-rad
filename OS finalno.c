
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// struktura

typedef struct Atribut
    {char ime[50];
    char tip[20];
    char null_status[10];
    struct Atribut *sledeci;}
Atribut;

typedef struct Tabela
    {char naziv[50];
    Atribut *atributi;
    struct Tabela *sledeca;}
Tabela;


// kreiranje i dodavanje atr

Atribut* kreirajAtribut(char *ime, char *tip, char *null_status)
    {Atribut *novi = (Atribut*)malloc(sizeof(Atribut));
    strcpy(novi->ime, ime);
    strcpy(novi->tip, tip);
    strcpy(novi->null_status, null_status);
    novi->sledeci = NULL;
    return novi;}

void dodajAtribut(Atribut **glava, char *ime, char *tip, char *null_status)
    {Atribut *novi = kreirajAtribut(ime, tip, null_status);
     if (*glava == NULL) {*glava = novi;}
     else {Atribut *temp = *glava;
     while (temp->sledeci != NULL)
            temp = temp->sledeci;
            temp->sledeci = novi;}}


//kreiranje i dodavanje tab

Tabela* kreirajTabelu(char *naziv)
    {Tabela *nova = (Tabela*)malloc(sizeof(Tabela));
    strcpy(nova->naziv, naziv);
    nova->atributi = NULL;
    nova->sledeca = NULL;
    return nova;}

void dodajTabelu(Tabela **glava, char *naziv)
    {Tabela *nova = kreirajTabelu(naziv);
    if (*glava == NULL) {*glava = nova;}
    else {Tabela *temp = *glava;
    while (temp->sledeca != NULL)
           temp = temp->sledeca;
           temp->sledeca = nova;}}



// za unos pod
void unosPodataka(Tabela **baza)
    {int broj_tabela, i, j;
    printf("Koliko tabela zelite da unesete? ");
    scanf("%d", &broj_tabela);
    getchar();

    for (i = 0; i < broj_tabela; i++)
        {char naziv[50];
         printf("\nNaziv tabele: ");
         fgets(naziv, 50, stdin);
         naziv[strcspn(naziv, "\n")] = 0;

         dodajTabelu(baza, naziv);

        // posl tabela
        Tabela *trenutna = *baza;
        while (trenutna->sledeca != NULL)
            trenutna = trenutna->sledeca;



//atr
    int broj_atributa;
    printf("Koliko atributa ima tabela '%s'? ", naziv);
    scanf("%d", &broj_atributa);
    getchar();

    for (j = 0; j < broj_atributa; j++)
        {char ime[50], tip[20], null_status[10];
         printf("\nIme atributa: ");
         fgets(ime, 50, stdin);
         ime[strcspn(ime, "\n")] = 0;

         printf("Tip (INT, VARCHAR...): ");
         fgets(tip, 20, stdin);
         tip[strcspn(tip, "\n")] = 0;

         printf("NULL ili NOT NULL: ");
         fgets(null_status, 10, stdin);
         null_status[strcspn(null_status, "\n")] = 0;

         dodajAtribut(&trenutna->atributi, ime, tip, null_status);}}}


// prikaz bp
void prikaziBazu(Tabela *baza)
    {if (baza == NULL) {printf("Baza je prazna.\n");
                       return;}

    printf("\n *BAZA PODATAKA* \n");

    while (baza != NULL)
    {printf("\nTabela: %s\n", baza->naziv);
     Atribut *a = baza->atributi;

     while (a != NULL)
     {printf("  - %s (%s, %s)\n", a->ime, a->tip, a->null_status);
     a = a->sledeci;}

     baza = baza->sledeca;
    }
}


// metabaza
void prikaziMetabazu(Tabela *baza)
    {printf("\n *METABAZA* \n");

    while (baza != NULL)
        {Atribut *a = baza->atributi;

         while (a != NULL)
         {printf("Metabaza: Tabela '%s' ima atribut '%s' tipa '%s' (%s)\n",
         baza->naziv, a->ime, a->tip, a->null_status);
         a = a->sledeci;}

         baza = baza->sledeca;
    }
}


// fajl snimanje
void snimi(Tabela *baza)
    {FILE *f = fopen("baza.txt", "w");

     while (baza != NULL)
        {Atribut *a = baza->atributi;

         while (a != NULL)
         {fprintf(f, "%s,%s,%s,%s\n",baza->naziv, a->ime, a->tip, a->null_status);
         a = a->sledeci;}

         baza = baza->sledeca;}

    fclose(f);
    printf("Sacuvano u fajl.\n");}




// ucitavanje iz fajla
Tabela* ucitaj() {
    FILE *f = fopen("baza.txt", "r");
    if (!f) {
        printf("Greska pri ucitavanju.\n");
        return NULL;}


    Tabela *baza = NULL;
    char tabela[50], ime[50], tip[20], null_status[10];

    while (fscanf(f, "%49[^,],%49[^,],%19[^,],%9[^\n]\n",tabela, ime, tip, null_status) == 4) {

        // dodavanje tab ako nema
        Tabela *t = baza;
        Tabela *nadjena = NULL;
        while (t != NULL) {
            if (strcmp(t->naziv, tabela) == 0) {
                nadjena = t;
                break;
            }
            t = t->sledeca;
        }

        if (nadjena == NULL) {
            dodajTabelu(&baza, tabela);

            t = baza;
            while (t->sledeca != NULL)
                t = t->sledeca;

            nadjena = t;
        }

        dodajAtribut(&nadjena->atributi, ime, tip, null_status);
    }

    fclose(f);
    return baza;
}



// glavni meni

void meni()
    {Tabela *baza = NULL;
    int izbor;

    do {
        printf("\n * MENI BAZE PODATAKA *\n Unesite zeljenu funkciju:\n");
        printf("1. Unos u bazu podataka\n");
        printf("2. Prikaz baze podataka\n");
        printf("3. Prikaz metabaze podataka\n");
        printf("4. Snimi u fajl\n");
        printf("5. Ucitaj iz fajla\n");
        printf("0. Izlaz\n");
        printf("Izbor: ");
        scanf("%d", &izbor);
        getchar();

        switch (izbor) {
            case 1:
                unosPodataka(&baza);
                break;
            case 2:
                prikaziBazu(baza);
                break;
            case 3:
                prikaziMetabazu(baza);
                break;
            case 4:
                snimi(baza);
                break;
            case 5:
                baza = ucitaj();
                break;
        }

    } while (izbor != 0);
}

int main() {
    meni();
    return 0;
}
