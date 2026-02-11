// Estructura para cada Pokemon
typedef struct
{
    char *nombre;
    char *tipo;
    int nivel;
    int vida;
    int defensa;
    int ataque;
    int velocidad;
    char *mov1;
    char *tipo_mov1;
    int potencia_mov1;
    char *mov2;
    char *tipo_mov2;
    int potencia_mov2;
} Pokemon;