#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <windows.h>
#include "pokemon.h"
Pokemon *jugador = NULL;
char nombre_jugador[10];
char eleccion_jugador[10];
void saludo();
void turra();
void mostrar_lista_pokemon(Pokemon pokemon[]);
void visualizar_caracteristicas_pokemon(Pokemon pokemon[], Pokemon **jugador);
Pokemon *elegir_pokemon(Pokemon pokemon[]);
void combate(Pokemon *jugador, Pokemon *maquina);
// MAIN
int main()
{

	SetConsoleOutputCP(CP_UTF8);
	srand(time(NULL));
	// Saludo
	saludo();
	getch();
	system("cls");
	turra();
	// Inicialización de los cinco pokes
	Pokemon pokemon[5] = {
		{"Pikachu", "Eléctrico", 15, 35, 40, 55, 90, "Placaje", "Normal", 40, "Chispa", "Eléctrico", 65},
		{"Eevee", "Normal", 15, 55, 50, 55, 55, "Rapidez", "Normal", 60, "Placaje", "Normal", 40},
		{"Charmander", "Fuego", 15, 39, 43, 52, 65, "Arañazo", "Normal", 40, "Ascuas", "Fuego", 40},
		{"Squirtle", "Agua", 15, 44, 65, 48, 43, "Mordisco", "Siniestro", 60, "Burbuja", "Agua", 50},
		{"Bulbasaur", "Planta", 15, 45, 49, 49, 45, "Látigo Cepa", "Planta", 40, "Placaje", "Normal", 40}};
	while (jugador == NULL)
	{
		// Listamos los pokes disponibles
		mostrar_lista_pokemon(pokemon);
		// El jugador puede visualizar tantas veces como quiera al poke seleccionado, hasta que elija a uno
		visualizar_caracteristicas_pokemon(pokemon, &jugador);
	}
	// La máquina elige aleatoriamente un poke de la lista, descartando el que ha elegido el jugador
	Pokemon *maquina = elegir_pokemon(pokemon);
	// Comienza el combate
	printf("\n\n+-----------------------------+\n");
	printf("|  ¡Que comience el combate!  |\n");
	printf("+-----------------------------+\n");
	getch();
	system("cls");
	// Combate
	combate(jugador, maquina);
	return 0;
}
// FUERA DE MAIN
void saludo()
{
	// Abrir archivo saludo
	FILE *archivo_saludo = fopen("saludo.txt", "r");
	if (archivo_saludo != NULL)
	{
		// Leer archivo línea por línea y mostrar contenido
		char buffer[256];
		while (fgets(buffer, sizeof(buffer), archivo_saludo))
		{
			printf("%s", buffer);
		}
		fclose(archivo_saludo);
	}
	else
	{
		// Mostrar saludo predeterminado si no se pudo abrir el archivo
		printf("\n\n¡Bienvenid@ a PokeScript!\n");
	}
}
void turra()
{
	// Momento turra
	printf("+-----------------+\n");
	printf("|¿Cómo te llamas? |\n");
	printf("+-----------------+\n");
	printf("> ");
	scanf("%s", nombre_jugador);
	printf("+-----------------------------------------------------------------------+\n");
	printf("|¡Hola, %s!%*s|\n", nombre_jugador, 63 - (int)strlen(nombre_jugador), "");
	printf("|A continuación voy a explicarte brevemente como funciona el juego.     |\n");
	printf("+-----------------------------------------------------------------------+\n");
	getch();
	system("cls");
	printf("+------------------------------------------------------------------------------------------------------------------------------+\n");
	printf("|En este juego vas a poder escoger un Pokemon y enfrentarte junto a él en un combate por turnos contra la máquina y su Pokemon.|\n");
	printf("|Las reglas son sencillas:                                                                                                     |\n");
	printf("|En cada turno se eligirá uno de los ataques disponibles, y el primer Pokemon en quedarse sin puntos de salud, pierde.         |\n");
	printf("+------------------------------------------------------------------------------------------------------------------------------+\n");
	getch();
	system("cls");
	printf("+---------------------------------------------------------------------------------------------------------+\n");
	printf("|Cada Pokemon dispone de una serie de características que los hacen únicos.                               |\n");
	printf("|Algunos destacan por su ataque, otros en cambio brillan por sus capacidades defensivas.                  |\n");
	printf("|En algunos casos, su fuerte será la resistencia, en otros será la velocidad.                             |\n");
	printf("+---------------------------------------------------------------------------------------------------------+\n");
	getch();
	printf("+---------------------------------------------------------------------------------------------------------+\n");
	printf("|Tanto el Pokemon que elijas como la estrategia que decidas seguir para ganar dependerán totalmente de ti.|\n");
	printf("|¡Prueba diferentes Pokemon y estrategias hasta dar con la combinación que más efectiva te resulte!       |\n");
	printf("+---------------------------------------------------------------------------------------------------------+\n");
	getch();
	printf("\n\e[2m\e[3mPulsa cualquier tecla cuando quieras empezar.\e[0m\e[1m");
	getch();
	system("cls");
}
void mostrar_lista_pokemon(Pokemon pokemon[])
{
	printf("+-------------------+\n");
	printf("|Pokemon disponibles|\n");
	printf("+-------------------+\n");
	printf("+-------------------+\n");
	for (int i = 0; i < 5; i++)
	{
		printf("|%-19s|\n", pokemon[i].nombre);
	}
	printf("+-------------------+\n");
}
void visualizar_caracteristicas_pokemon(Pokemon pokemon[], Pokemon **jugador)
{
	printf("+----------------------------------------------------+\n");
	printf("|Selecciona un Pokemon para ver sus características: |\n");
	printf("+----------------------------------------------------+\n");
	printf("> ");
	scanf("%19s", eleccion_jugador);
	for (int i = 0; i < 5; i++)
	{
		if (stricmp(eleccion_jugador, pokemon[i].nombre) == 0)
		{
			// Mostrar dibujo ASCII
			char ascii[20];
			switch (i)
			{
			case 0:
				strcpy(ascii, "pikachu.txt");
				break;
			case 1:
				strcpy(ascii, "eevee.txt");
				break;
			case 2:
				strcpy(ascii, "charmander.txt");
				break;
			case 3:
				strcpy(ascii, "squirtle.txt");
				break;
			case 4:
				strcpy(ascii, "bulbasaur.txt");
				break;
			default:
				break;
			}
			FILE *fp;
			char c;
			fp = fopen(ascii, "r");
			if (fp)
			{
				printf("\n");
				while ((c = getc(fp)) != EOF)
					putchar(c);
				fclose(fp);
			}
			printf("\n\nCARACTERÍSTICAS \t\tMOVIMIENTOS\n\n- Nivel: %d\t\t       - %-*s: %d de potencia, tipo %-*s\n- Tipo:%-*s\t       - %-*s: %d de potencia, tipo %-*s \n- Puntos de vida: %d\n- Puntos de defensa: %d\n- Puntos de ataque: %d\n- Velocidad: %d\n", pokemon[i].nivel, 10, pokemon[i].mov1, pokemon[i].potencia_mov1, 10, pokemon[i].tipo_mov1, 10, pokemon[i].tipo, 10, pokemon[i].mov2, pokemon[i].potencia_mov2, 10, pokemon[i].tipo_mov2, pokemon[i].vida, pokemon[i].defensa, pokemon[i].ataque, pokemon[i].velocidad);
			printf("\n+----------------------------+\n");
			printf("|¿Eliges a %s? (S/N)%*s |\n", pokemon[i].nombre, 10 - (int)strlen(pokemon[i].nombre), "");
			printf("+----------------------------+\n");
			char respuesta;
			printf("> ");
			scanf(" %c", &respuesta);
			if (toupper(respuesta) == 'S')
			{
				system("cls");
				*jugador = &pokemon[i];
				printf("\n+-----------------------------------------+\n");
				printf("|%-*s eligió a %-*s.%*s|\n", strlen(nombre_jugador), nombre_jugador, strlen((*jugador)->nombre), (*jugador)->nombre, 30 - strlen(nombre_jugador) - strlen((*jugador)->nombre), "");
				printf("+-----------------------------------------+\n");
				// Mostrar dibujo ASCII otra veeeeeeeez
				char ascii[20];
				switch (i)
				{
				case 0:
					strcpy(ascii, "pikachu.txt");
					break;
				case 1:
					strcpy(ascii, "eevee.txt");
					break;
				case 2:
					strcpy(ascii, "charmander.txt");
					break;
				case 3:
					strcpy(ascii, "squirtle.txt");
					break;
				case 4:
					strcpy(ascii, "bulbasaur.txt");
					break;
				default:
					break;
				}
				FILE *fp;
				char c;
				fp = fopen(ascii, "r");
				if (fp)
				{
					printf("\n");
					while ((c = getc(fp)) != EOF)
						putchar(c);
					fclose(fp);
				}
				getch();
				return;
			}
			else
			{
				printf("+------------------------------------+\n");
				printf("|¿No te convence? Probemos de nuevo. |\n");
				printf("+------------------------------------+\n");
				getch();
				system("cls");
			}
		}
	}
}
Pokemon *elegir_pokemon(Pokemon pokemon[])
{
	int eleccion_maquina = rand() % 5;
	while (&pokemon[eleccion_maquina] == jugador)
	{
		eleccion_maquina = rand() % 5;
	}
	Pokemon *maquina = &pokemon[eleccion_maquina];
	printf("\n+----------------------------------------+\n");
	printf("|La máquina eligió a %.*s.%*s|\n", strlen(maquina->nombre), maquina->nombre, 20 - strlen(maquina->nombre) - 1, "");
	printf("+----------------------------------------+\n\n");
	switch (eleccion_maquina)
	{
	case 0:
		FILE *pikachuascii = fopen("pikachu.txt", "r");
		if (pikachuascii != NULL)
		{
			char c;
			while ((c = fgetc(pikachuascii)) != EOF)
			{
				printf("%c", c);
			}
			fclose(pikachuascii);
		}
		break;
	case 1:
		FILE *eeveeascii = fopen("eevee.txt", "r");
		if (eeveeascii != NULL)
		{
			char c;
			while ((c = fgetc(eeveeascii)) != EOF)
			{
				printf("%c", c);
			}
			fclose(eeveeascii);
		}
		break;
	case 2:
		FILE *charmanderascii = fopen("charmander.txt", "r");
		if (charmanderascii != NULL)
		{
			char c;
			while ((c = fgetc(charmanderascii)) != EOF)
			{
				printf("%c", c);
			}
			fclose(charmanderascii);
		}
		break;
	case 3:
		FILE *squirtleascii = fopen("squirtle.txt", "r");
		if (squirtleascii != NULL)
		{
			char c;
			while ((c = fgetc(squirtleascii)) != EOF)
			{
				printf("%c", c);
			}
			fclose(squirtleascii);
		}
		break;
	case 4:
		FILE *bulbasaurascii = fopen("bulbasaur.txt", "r");
		if (bulbasaurascii != NULL)
		{
			char c;
			while ((c = fgetc(bulbasaurascii)) != EOF)
			{
				printf("%c", c);
			}
			fclose(bulbasaurascii);
		}
		break;
	default:
		printf("\nError: elección inválida.\n");
		break;
	}
	return maquina;
}
void combate(Pokemon *jugador, Pokemon *maquina)
{
	// Bucle combate hasta que uno de los pokes se debilite
	while (jugador->vida > 0 && maquina->vida > 0)
	{
		// Turno jugador
		while (1)
		{
			printf("\n\nTurno de %s.\n\n¿Qué hará %s?\n", nombre_jugador, jugador->nombre);
			// Listar ataques
			printf("1. %s\n", jugador->mov1);
			printf("2. %s\n", jugador->mov2);
			// Pedir al jugador que elija un ataque
			int eleccion_ataque;
			while (1)
			{
				printf("\nElige un ataque (1-2): ");
				scanf("%d", &eleccion_ataque);
				if (eleccion_ataque == 1 || eleccion_ataque == 2)
				{
					break;
				}
				else
				{
					printf("\nOpción inválida. ");
				}
			}
			// Calcular el daño del ataque aleatoriamente
			int pupa_jugador = rand() % 15 + 1;
			// Reducir los PS del Pokemon de la máquina según el daño causado
			maquina->vida -= pupa_jugador;
			// Verificar que los PS no bajen de 0 porque me da TOC que tengan valores negativos
			maquina->vida = (maquina->vida < 0) ? 0 : maquina->vida;
			// Mostrar el resultado del ataque
			printf("\n¡%s usó %s!", jugador->nombre, eleccion_ataque == 1 ? jugador->mov1 : jugador->mov2);
			getch();
			printf("\n%s ha perdido %d puntos de salud.", maquina->nombre, pupa_jugador);
			// Mostrar los PS restantes del Pokemon de la máquina
			printf("\n%s ahora tiene %d puntos de salud restantes.\n", maquina->nombre, maquina->vida);
			// Si el poke de la máquina se queda sin vida, termina el combate y gana el jugador
			if (maquina->vida <= 0)
			{
				getch();
				system("cls");
				printf("\n\n¡%s ha sido debilitado! La máquina ha perdido.\n¡%s y su %s han ganado!\n", maquina->nombre, nombre_jugador, jugador->nombre);
				break;
			}
			getch();
			// Turno de la máquina
			printf("\nTurno de la máquina.\n\n");
			// La máquina elige un ataque aleatorio
			int eleccion_ataque_maquina = rand() % 2 + 1;
			// Calcular el daño del ataque aleatoriamente
			int pupa_maquina = rand() % 15 + 1;
			// Reducir los PS del Pokemon del jugador según el daño causado
			jugador->vida -= pupa_maquina;
			// Verificar que los PS no bajen de 0
			jugador->vida = (jugador->vida < 0) ? 0 : jugador->vida;
			// Mostrar el resultado del ataque de la máquina
			printf("¡%s usó %s!", maquina->nombre, eleccion_ataque_maquina == 1 ? maquina->mov1 : maquina->mov2);
			getch();
			printf("\n%s ha perdido %d puntos de salud.", jugador->nombre, pupa_maquina);
			// Mostrar los PS restantes del Pokemon del jugador
			printf("\n%s ahora tiene %d puntos de salud restantes.\n", jugador->nombre, jugador->vida);
			getch();
			system("cls");
			// Si el poke del jugador se queda sin vida, termina el combate y gana la máquina
			if (jugador->vida <= 0)
			{
				system("cls");
				printf("\n\n%s ha sido debilitado. %s ha perdido.\n¡La máquina y su %s han ganado!\n", jugador->nombre, nombre_jugador, maquina->nombre);
				break;
			}
		}
		getch();
		system("cls");
	}
}
/*BORRADORES*/
/*
// Formula pupa combate (rota)
pupa = ataque_poke / 100 x potencia_mov - (defensa_poke_rival / 10)

// ASCII
#include <stdio.h>
#define MAX_LEN 128

void print_image(FILE *fptr);

int main(void)
{
	char *filename = "pikachu.txt";
	FILE *fptr = NULL;

	if ((fptr = fopen(filename, "r")) == NULL)
	{
		fprintf(stderr, "error opening %s\n", filename);
		return 1;
	}

	print_image(fptr);

	fclose(fptr);
	getch();
	return 0;
}

void print_image(FILE *fptr)
{
	char read_string[MAX_LEN];

	while (fgets(read_string, sizeof(read_string), fptr) != NULL)
		printf("%s", read_string);
}
				*/