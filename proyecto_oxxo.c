#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define RESET "\x1b[0m"
#define RED   "\x1b[31m"
#define GREEN "\x1b[32m"

//variables globales
static double total_ventas = 0.0;
struct Usuario {
    char name[50];
    char password[50];
};
struct Producto {
    char nombre[100];
    float precio;
    int cantidad;
};

static struct Producto inventario[] = {
    {"Coca-Cola",15.0,50},
    {"Sabritas 45g",12.0,100},
    {"Gansito",18.0,75},
    {"Agua 1L",14.0,80}
};
static struct Usuario usuarios[] = {
    {"admin",   "admin123"},
    {"David",   "david2025"},
    {"Abraham", "abra2024"}
};

static size_t total_products = sizeof(inventario)/sizeof(inventario[0]);
static size_t total_users = sizeof(usuarios)/sizeof(usuarios[0]);

short printMenu(char* options[], int length, char* title);
void cleanScreen();
bool IsValidOption(short option,int optionsLength);
void RecargaTelefonica();
void realizarCobro(double monto);
void cleanBuffer();
void printInventory();
void registrarProductos();

int main()
{
    char name[50];
    char password[50];
    bool successUser = false;

    do {
        printf("%s\n=====================BIENVENIDO=======================",GREEN);
        printf("\nInicio de sesion");

        printf("\nNombre de Usuario: ");
        fgets(name, sizeof(name), stdin);
        name[strcspn(name, "\n")] = '\0';

        printf("Contraseña: ");
        fgets(password, sizeof(password), stdin);
        password[strcspn(password, "\n")] = '\0';

        for (int i = 0; i < total_users; i++) {
            successUser =
                strcmp(usuarios[i].name, name) == 0 &&
                strcmp(usuarios[i].password, password) == 0;

            if (successUser) 
                break;
        }

        if (!successUser) {
            printf("%s\nUsuario o contraseña incorrecta, intenta de nuevo%s", RED, RESET);
        }

    } while (!successUser);

    cleanScreen();
    printf("%sBienvenido %s!!%s", GREEN, name, RESET);

    char* opciones[] = {
        "Registrar Productos",
        "Recarga Telefonica",
        "Inventario",
        "Corte de Caja",
        "Salir"
    };

    int menuLength = sizeof(opciones) / sizeof(opciones[0]);
    short option = 0;

    while(option != menuLength) {
        option = printMenu(opciones, menuLength, "MENU PRINCIPAL");

        switch(option) {
            case 1:
                registrarProductos();
                break;
            case 2:
                RecargaTelefonica();
                break;
            case 3:
                printInventory();
                break;
                
            case 5:
                cleanScreen();
                printf("%s\nFinalizacion del programa!%s",GREEN,RESET);
                break;
            default:
                printf("%s\nOpcion no valida.%s",RED,RESET);
                option = 0;
                break;
        }
    }

    return 0;
}

//Funcion de registro de productos (compra por parte del cliente)
void registrarProductos() {
    printInventory();
    short option;

    printf("\nSeleccione el producto a comprar: ");
    scanf("%hd",&option);
    cleanBuffer();

    if(!IsValidOption(option,total_products)) {
        printf("%s\nOpcion invalida.%s",RED,RESET);
        return;
    }

    struct Producto selectedProduct = inventario[option - 1];
    int cantidad_a_comprar = 0;

    printf("\nCantidad a comprar de %s (Disponibles: %d): ",selectedProduct.nombre,selectedProduct.cantidad);
    scanf("%d",&cantidad_a_comprar);

    cleanBuffer();
}

void printInventory() {
    cleanScreen();
    printf("\n%sProductos Disponibles:%s",GREEN,RESET);

    for(int i=0;i<total_products;i++) {
        printf("\n%s\t%.2f\tDisponibles: %d",inventario[i].nombre,
           inventario[i].precio,
           inventario[i].cantidad);
    }
}

short printMenu(char* options[], int length, char* title)
{
    short option;
    do {
        printf("\n===============================================");
        printf("\n\t%s", title);
        printf("\n===============================================");
        printf("\nIngrese el numero de la opcion deseada:");

        for (int i = 0; i < length; i++) {
            printf("\n%d. %s", i + 1, options[i]);
        }

        printf("\n");
        scanf("%hd",&option);
        cleanBuffer();

        if(!IsValidOption(option,length)) {
            printf("%s\nOpcion no valida, intente de nuevo.%s",RED,RESET);
        }
    }while(!IsValidOption(option,length) && option != length);

    return option;
}

void RecargaTelefonica() {
    char* companias[] = {
        "Telcel",
        "Movistar",
        "AT&T",
        "Cancelar"
    };

    cleanScreen();
    int companiasLength = sizeof(companias) / sizeof(companias[0]);
    short compania = printMenu(companias,companiasLength,"RECARGA TELEFONICA");

    if(compania == companiasLength) {
        return;
    }

    char* montos[] = {
        "20$",
        "50$",
        "100$",
        "150$",
        "200$",
        "500$",
        "Regresar"
    };
    double valoresMontos[] = {20,50,100,150,200,500};

    cleanScreen();
    int montosLength = sizeof(montos) / sizeof(montos[0]);
    short monto = printMenu(montos,montosLength,"MONTO DE RECARGA");

    if(monto == montosLength) {
        RecargaTelefonica();
    }

    cleanScreen();
    const short PHONE_LENGTH = 10;

    char telefono[50];
    char telefono_confirm[50];

    bool IsValidPhoneInput = false;

    printf("\n%sMonto de recarga de [%s] con compania [%s]", GREEN,
       montos[monto - 1], companias[compania - 1]);

    do {
        printf("\n%sIngrese numero de telefono: ", RESET);
        fgets(telefono, sizeof(telefono), stdin);
        telefono[strcspn(telefono, "\n")] = '\0';

        printf("Confirme numero de telefono: ");
        fgets(telefono_confirm, sizeof(telefono_confirm), stdin);
        telefono_confirm[strcspn(telefono_confirm, "\n")] = '\0';

        IsValidPhoneInput =
            strlen(telefono) == PHONE_LENGTH &&
            strspn(telefono, "0123456789") == PHONE_LENGTH &&
            strcmp(telefono, telefono_confirm) == 0;

        if (!IsValidPhoneInput) {
            printf("\n%sNumero de telefono invalido o no coinciden, intente de nuevo.%s",
                RED, RESET);
        }

    } while (!IsValidPhoneInput);
    
    cleanScreen();

    realizarCobro(valoresMontos[monto - 1]);
}

bool IsValidOption(short option,int optionsLength) {
    return option >= 1 && option <= optionsLength;
}

void cleanScreen() {
    system("cls||clear");
}

void cleanBuffer() {
    int c;
    while((c = getchar() != '\n' && c != EOF));
}

void realizarCobro(double monto) {
    double pago;

    printf("\nTotal a pagar: $%.2f",monto);
    printf("\nPago del cliente: $");

    scanf("%lf",&pago);
    if(pago < monto) {
        printf("%sPago insuficiente. Operacion cancelada.%s",RED,RESET);
        return;
    }

    double cambio = pago - monto;
    printf("%sPago realizado con exito. \nCambio: $%.2f%s",GREEN,cambio,RESET);
    total_ventas += monto;
}