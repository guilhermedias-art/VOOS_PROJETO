#include <stdio.h>
#include <conio.h>
#include <locale.h>
#include <ctype.h>
#include <string.h>

#define NEGRITO "\033[1;37m"
#define AZUL "\033[1;34m"
#define VERDE "\033[1;32m"
#define VERMELHO "\033[1;31m"
#define CIANO "\033[1;36m"
#define RESET "\033[0m"

#define S_CIDADE 30
#define MAXESC 5
#define MAXVOOS 15

typedef struct Voo{
	int cod;
	char origem[S_CIDADE];
	char destino[S_CIDADE];
	int n_escalas;
	char escalas[MAXESC][S_CIDADE];
} Voos;

int checkforequalcods(Voos voo[], int qt, int cod){
	if(qt == 0)
	{
		return 0;
	}

	int i;

	for(i = 0; i < qt; i++)
	{
		if(cod == voo[i].cod)
		{
			return 1;
		}
	}

	return 0;
}

int getposbycod(Voos voo[], int qt, int cod){
	int i;
	
	if(qt == 0){
		return 0;
	}
	
	for(i = 0; i < qt; i++){
		if(voo[i].cod == cod){
			return i;
		}
	}
	
	return -1; 
}

void strupper(char text[]){
	int i = 0;
	while(text[i] != '\0')
	{
		text[i] = tolower(text[i]);
		i++;
	}
}

void headerlogo(char text[50]){
	printf(RESET "+------------------------------------------------------------------+\n");
	printf("|               " AZUL " bem vindo ao VOE SEMPRE, VOE FELIZ " RESET "               |");
	printf("\n+------------------------------------------------------------------+\n|");
	printf(NEGRITO "%50s                |\n" RESET, text);
	printf("+------------------------------------------------------------------+\n");
}

void showflight(Voos voo){
	int i;

	printf("+---------------------------------------------+\n");
	printf("| código voo | %30d |\n", voo.cod);
	printf("|     origem | %30s |\n", voo.origem);
	printf("|    destino | %30s |\n", voo.destino);
	printf("| nº escalas | %30d |\n", voo.n_escalas);
	if(voo.n_escalas > 0)
	{	
		printf("+---------------------------------------------+\n");
		for(i = 0; i < voo.n_escalas; i++){
			printf("|  %dª escala | %30s |\n", i + 1,voo.escalas[i]);
		}
	}
	printf("+---------------------------------------------+\n");
}

void showflights(Voos voo[], int qt){
	int i, j = 0;
	for(i = 0; i < qt; i++)
	{
		if(voo[i].cod != -1)
		{
			if(j%2==0)
			{
				printf(CIANO);
			}
			showflight(voo[i]);
			printf(RESET);
			j++;
		}
	}
}

int mainmenu(){
	int opt;

	headerlogo("Menu Principal");

	printf("| "NEGRITO"Pressione "VERDE"(1)"RESET" para -> "NEGRITO"Incluir voo"RESET"                                |\n");
	printf("| "NEGRITO"Pressione "VERDE"(2)"RESET" para -> "NEGRITO"Alterar voo"RESET"                                |\n");
	printf("| "NEGRITO"Pressione "VERDE"(3)"RESET" para -> "NEGRITO"Apagar voo"RESET"                                 |\n");
	printf("| "NEGRITO"Pressione "VERDE"(4)"RESET" para -> "NEGRITO"Pesquisar quantos voos saem de tal cidade"RESET"  |\n");
	printf("| "NEGRITO"Pressione "VERDE"(5)"RESET" para -> "NEGRITO"Pesquisar menor voo entre cidades"RESET"          |\n");
	printf("| "NEGRITO"Pressione "VERDE"(6)"RESET" para -> "NEGRITO"Pesquisar todos os voos entre cidades"RESET"      |\n");
	printf("| "NEGRITO"Pressione "VERDE"(7)"RESET" para -> "NEGRITO"Mostrar todos os voos"RESET"                      |\n");
	printf("+------------------------------------------------------------------+\n");
	printf("| "NEGRITO"Pressione "VERMELHO"(8)"RESET" para -> "NEGRITO"Sair do sistema"RESET"                            |\n");
	printf("+------------------------------------------------------------------+\n");

	printf("\nInsira o digito da opção desejada: "VERDE);
	scanf("%d", &opt);
	printf(RESET);

	return opt;
}

void option1(Voos voo[], int *qt){
	system("cls");
	
	int i, verifier = 0, pos;

	for(i = 0; i < MAXVOOS; i++)
	{	
		if(voo[i].cod == -1)
		{
			pos = i;
			i = MAXVOOS;
		}
	}

	headerlogo("Incluir Voos");
	printf("\nInsira o código do voo de número "NEGRITO"%d"RESET": " VERDE, *qt + 1);
	scanf("%d", &voo[pos].cod);
	
	while(!verifier){
		while(voo[pos].cod < 0)
		{
			printf(VERMELHO"O código deve ser um valor maior ou igual a 0 (zero)!"RESET"Insira um código diferente: ");
			scanf("%d", &voo[pos].cod);
		}
		while(checkforequalcods(voo, *qt, voo[pos].cod))
		{
			printf(VERMELHO"O código %d já existe!"RESET" Insira um código diferente: "VERDE, voo[pos].cod);
			scanf("%d", &voo[pos].cod);
		}
		if(!checkforequalcods(voo, *qt, voo[pos].cod) && voo[pos].cod > 0){
			verifier = 1;
		}
	}
	
	printf(RESET);

	printf(RESET"Insira a origem do voo de número "NEGRITO"%d"RESET": "VERDE, *qt + 1);
	fflush(stdin);
	gets(voo[pos].origem);

	printf(RESET"Insira o destino do voo de número "NEGRITO"%d"RESET": "VERDE, *qt + 1);
	fflush(stdin);
	gets(voo[pos].destino);

	printf(RESET"Insira a quantidade de escalas do voo (máx. 5): "VERDE, *qt + 1);
	scanf("%d", &voo[pos].n_escalas);

	while(voo[pos].n_escalas > 5)
	{
		printf(VERMELHO"O número inserido (%d) excede o máximo (5)!"RESET" Insira novamente: "NEGRITO, voo[pos].n_escalas);
		scanf("%d", &voo[pos].n_escalas);
	}
	
	if(voo[pos].n_escalas > 0)
	{
		for(i = 0; i < voo[pos].n_escalas; i++)
		{
			printf(RESET"Insira a "CIANO"%dª"RESET" escala do voo de número "NEGRITO"%d"RESET": "VERDE, i + 1, *qt + 1);
			fflush(stdin);
			gets(voo[pos].escalas[i]);
		}
	}

	system("cls");
	headerlogo("Incluir Voos");
	showflight(voo[pos]);
	printf(VERDE"\nVoo de código %d foi inserido com sucesso. ", voo[pos].cod);
	system("pause");
	printf(RESET);
	
	*qt += 1;
}

void option2(Voos voo[], int qt){
	
	int i, cod, verifier = 0;
	char confirmar = 'n';
	Voos carry;
	
	do
	{
		system("cls");
	
		headerlogo("Alterar Voo");
		showflights(voo, qt);
		
		printf("Insira o código do voo que deseja alterar: "VERDE);
		scanf("%d", &cod);
		
		while(getposbycod(voo, qt, cod) == -1)
		{
			printf(VERMELHO"Código não encontrado."RESET" Insira novamente: "VERDE);
			scanf("%d", &cod);
		}
		printf(RESET);
		
		system("cls");
		
		cod = getposbycod(voo, qt, cod);
		headerlogo("Alterar Voo");
		showflight(voo[cod]);
		printf("É este o voo que deseja alterar? Insira "VERDE"'S'"RESET" para confirmar, "VERDE"'N'"RESET" para alterar o voo selecionado, e "VERDE"'C'"RESET" ou qualquer outro caractere para cancelar: "VERDE);
		fflush(stdin);
		confirmar = getchar();
		//scanf("%c", &confirmar);
	}
	while(toupper(confirmar) == 'N');
	
	if(toupper(confirmar) == 'S')
	{
		printf(RESET);
		system("cls");
		headerlogo("Alterar Voo");
		
		printf("Alterar código do voo: "CIANO"%d"RESET" -> "VERDE, voo[cod].cod);
		scanf("%d", &carry.cod);
		
		while(!verifier)
		{
			while(checkforequalcods(voo, qt, carry.cod) && getposbycod(voo, qt, carry.cod) != cod)
			{
				printf(VERMELHO"O código %d já existe!"RESET" Mantenha o código ou insira um diferente: "VERDE, carry.cod);
				scanf("%d", &carry.cod);
			}
			
			while(carry.cod < 0)
			{
				printf(VERMELHO"O código deve ser um valor maior ou igual a 0 (zero)!"RESET"Insira um código diferente: ");
				scanf("%d", &carry.cod);
			}
			
			if(!(checkforequalcods(voo, qt, carry.cod) && getposbycod(voo, qt, carry.cod) != cod) && carry.cod >= 0)
			{
				verifier = 1;
			}
		}
		
		
		printf(RESET"Alterar cidade de origem: "CIANO"%s"RESET" -> "VERDE, voo[cod].origem);
		fflush(stdin);
		gets(carry.origem);
		
		
		printf(RESET"Alterar cidade de destino: "CIANO"%s"RESET" -> "VERDE, voo[cod].destino);
		fflush(stdin);
		gets(carry.destino);
		
		printf(RESET"Alterar número de escalas: "CIANO"%d"RESET" -> "VERDE, voo[cod].n_escalas);
		scanf("%d", &carry.n_escalas);
		
		
		while(carry.n_escalas > 5)
		{
			printf(VERMELHO"O número inserido (%d) excede o máximo (5)!"RESET" Insira novamente: "NEGRITO, carry.n_escalas);
			scanf("%d", &carry.n_escalas);
		}
		
		for(i = 0; i < carry.n_escalas; i++)
		{
			if(i < voo[cod].n_escalas)
			{
				printf(RESET"Alterar "CIANO"%dª"RESET" escala: "CIANO"%s"RESET" -> ", i + 1, voo[cod].escalas[i]);
			}
			else
			{
				printf(RESET"Nova "CIANO"%dª"RESET" escala: ", i + 1);
			}
			fflush(stdin);
			gets(carry.escalas[i]);
		}
		
		printf(RESET);
		system("cls");
		headerlogo("Alterar Voo");
		
		printf(VERDE"Antigo voo: \n"RESET);
		showflight(voo[cod]);
		
		printf(VERDE"Novo voo: \n"RESET);
		showflight(carry);
		
		printf("Insira 'S' para confirmar a alteração. Qualquer outro caractere para cancelar: ");
		fflush(stdin);
		confirmar = getchar();
		//scanf("%c", &confirmar);
		
		if(toupper(confirmar) == 'S')
		{
			voo[cod].cod = carry.cod;
			
			strcpy(voo[cod].origem, carry.origem);
			strcpy(voo[cod].destino, carry.destino);
			
			for(i = 0; i < MAXESC; i++)
			{
				if(i > carry.n_escalas)
				{
					voo[cod].escalas[i][0] = '\0';
				}
				else
				{
					strcpy(voo[cod].escalas[i], carry.escalas[i]);
				}
			}
			
			voo[cod].n_escalas = carry.n_escalas;
			
			printf(VERDE"Alteração ");
		}
		printf("concluido/a. ");
		system("pause");
	}
}

void option3(Voos voo[], int *qt){
	int cod;
	char confirmar;
	
	do
	{
		system("cls");
	
		headerlogo("Apagar Voo");
		showflights(voo, *qt);
		
		printf("Insira o código do voo que deseja apagar: "VERMELHO);
		scanf("%d", &cod);
		
		while(getposbycod(voo, *qt, cod) == -1)
		{
			printf(VERMELHO"Código não encontrado."RESET" Insira novamente: "VERMELHO);
			scanf("%d", &cod);
		}
		printf(RESET);
		
		system("cls");
		
		cod = getposbycod(voo, *qt, cod);
		headerlogo("Alterar Voo");
		showflight(voo[cod]);
		printf("É este o voo que deseja apagar? Insira "VERMELHO"'S'"RESET" para confirmar, "VERMELHO"'N'"RESET" para alterar o voo selecionado, e "VERDE"'C'"RESET" ou qualquer outro caractere para cancelar: "VERMELHO);
		fflush(stdin);
		confirmar = getchar();
		//scanf("%c", &confirmar);
	}
	while(toupper(confirmar) == 'N');
	printf(NEGRITO);
	if(toupper(confirmar) == 'S')
	{
		cod = getposbycod(voo, *qt, cod);
		voo[cod].cod = -1;
		printf(VERMELHO"Ação de exclusão de voo ");
		*qt-=1;
	}
	printf("concluido/a. ");
	system("pause");
}

void option4(Voos voo[], int qt){
	int i, j = 0;
	int pos[MAXVOOS];
	char cidade[S_CIDADE], confirmar;
	
	do
	{
		confirmar = 'n';
		system("cls");
		headerlogo("Pesquisar voos que partem de tal cidade");
		
		printf("Insira a cidade origem de interesse: "VERDE);
		fflush(stdin);
		gets(cidade);
		
		for(i = 0; i < MAXVOOS; i++)
		{
			if(voo[i].cod >= 0 && strcmp(voo[i].origem, cidade) == 0){
				pos[j] = i;
				j+=1;
			}
		}
		
		system("cls");
		headerlogo("Pesquisar voos que partem de tal cidade");
		
		if(j - 1 < 0)
		{
			printf("\nNenhum voo partindo de %s foi encontrado. Se deseja inserir uma cidade novamente, insira "VERDE"'S'"RESET", caso deseje encerrar a pesquisa insira qualquer outro caractere: ", cidade);
			fflush(stdin);
			confirmar = getchar();
		}
		else
		{
			printf("Voos que partem de "VERDE"%s"RESET":\n", cidade);
			for(i = 0; i < j; i++)
			{
				if(i%2 == 0)
				{
					printf(CIANO);
				}
				showflight(voo[pos[i]]);
				printf(RESET);
			}
		}
	}
	while(toupper(confirmar) == 'S');
	printf(NEGRITO"\nAção concluida. ");
	system("pause");
}

void option5(Voos voo[], int qt){
	int i, j = 0;
	int pos = -1, menor = 6;
	char origem[S_CIDADE], destino[S_CIDADE], confirmar;
	
	do
	{
		confirmar = 'n';
		
		system("cls");
		headerlogo("Pesquisar menor voo entre cidades");
		
		printf("\nInsira a cidade origem de interesse: "VERDE);
		fflush(stdin);
		gets(origem);
		
		printf(RESET"Insira a cidade destino de interesse: "VERDE);
		fflush(stdin);
		gets(destino);
		
		for(i = 0; i < MAXVOOS; i++)
		{
			if(voo[i].cod >= 0 && voo[i].n_escalas < menor && strcmp(voo[i].origem, origem) == 0 && strcmp(voo[i].destino, destino) == 0)
			{
				pos = i;
				menor = voo[i].n_escalas;
			}
		}
		
		system("cls");
		headerlogo("Pesquisar menor voo entre cidades");
		
		if(pos == -1)
		{
			printf("\nNenhum voo entre %s e %s foi encontrado. Se deseja inserir uma cidade novamente, insira "VERDE"'S'"RESET", caso deseje encerrar a pesquisa insira qualquer outro caractere: ", origem, destino);
			fflush(stdin);
			confirmar = getchar();
		}
		else
		{
			printf(VERDE"\nO menor voo entre %s e %s: \n"RESET, voo[pos].origem, voo[pos].destino);
			showflight(voo[pos]);
		}
	}
	while(toupper(confirmar) == 'S');
	printf(NEGRITO"\nAção concluida. ");
	system("pause");
}

void option6(Voos voo[], int qt){
	int i, j = 0;
	int pos[MAXVOOS];
	char origem[S_CIDADE], destino[S_CIDADE], confirmar;
	
	do
	{
		confirmar = 'n';
		
		system("cls");
		headerlogo("Pesquisar voos entre cidades");
		
		printf("Insira a cidade origem de interesse: "VERDE);
		fflush(stdin);
		gets(origem);
		
		printf(RESET"Insira a cidade destino de interesse: "VERDE);
		fflush(stdin);
		gets(destino);
		
		for(i = 0; i < MAXVOOS; i++)
		{
			if(voo[i].cod >= 0 && strcmp(voo[i].origem, origem) == 0 && strcmp(voo[i].destino, destino) == 0){
				pos[j] = i;
				j+=1;
			}
		}
		
		system("cls");
		headerlogo("Pesquisar voos entre cidades");
		
		if(pos == -1)
		{
			printf("\nNenhum voo entre %s e %s foi encontrado. Se deseja inserir uma cidade novamente, insira "VERDE"'S'"RESET", caso deseje encerrar a pesquisa insira qualquer outro caractere: ", origem, destino);
			fflush(stdin);
			confirmar = getchar();
		}
		else
		{
			printf(VERDE"O menor voo entre %s e %s: \n"RESET, origem, destino);
			for(i = 0; i < j; j++)
			{
				if(i%2 == 0)
				{
					printf(CIANO);
				}
				showflight(voo[pos[i]]);
				printf(RESET);
			}
		}
	}
	while(toupper(confirmar) == 'S');
	printf(NEGRITO"\nAção concluida. ");
	system("pause");
}

void option7(Voos voo[], int qt){
	system("cls");
	headerlogo("Mostrar todos os voos");
	showflights(voo, qt);
	
	printf(NEGRITO"\n");
	system("pause");
}

void cleanandinicialize(Voos voo[]){
	int i;
	for(i = 0; i < MAXVOOS; i++)
	{
		voo[i].cod = -1;
	}
}

int main(){
	setlocale(LC_ALL, "portuguese");

	Voos voos[MAXVOOS];
	cleanandinicialize(voos);

	int option = 0, action = 1, n_voos = 0;

	while (action == 1)
	{
		switch (option)
		{
		case 0:
			option = mainmenu();
			break;
		
		case 1:
			option1(voos, &n_voos);
			system("cls");
			option = 0;
			break;

		case 2:
			if(n_voos > 0)
			{
				option2(voos, n_voos);
				system("cls");
				option = 0;
			}
			else
			{
				printf(CIANO"Insira ao menos 1 voo para habilitar a opção. ");
				system("pause");
				system("cls");
				option = 0;
			}
			break;

		case 3:
			if(n_voos > 0)
			{
				option3(voos, &n_voos);
				system("cls");
				option = 0;
			}
			else
			{
				printf(CIANO"Insira ao menos 1 voo para habilitar a opção. ");
				system("pause");
				system("cls");
				option = 0;
			}
			break;

		case 4:
			if(n_voos > 0)
			{
				option4(voos, n_voos);
				system("cls");
				option = 0;
			}
			else
			{
				printf(CIANO"Insira ao menos 1 voo para habilitar a opção. ");
				system("pause");
				system("cls");
				option = 0;
			}
			break;

		case 5:
			if(n_voos > 0)
			{
				option5(voos, n_voos);
				system("cls");
				option = 0;
			}
			else
			{
				printf(CIANO"Insira ao menos 1 voo para habilitar a opção. ");
				system("pause");
				system("cls");
				option = 0;
			}
			break;
			
		case 6:
			if(n_voos > 0)
			{
				option6(voos, n_voos);
				system("cls");
				option = 0;
			}
			else
			{
				printf(CIANO"Insira ao menos 1 voo para habilitar a opção. ");
				system("pause");
				system("cls");
				option = 0;
			}
			break;

		case 7:
			if(n_voos > 0)
			{
				option7(voos, n_voos);
				system("cls");
				option = 0;
			}
			else
			{
				printf(CIANO"Insira ao menos 1 voo para habilitar a opção. ");
				system("pause");
				system("cls");
				option = 0;
			}
			break;
			
		case 8:
			action = 0;
			break;

		default:
			system("cls");
			option = 0;
			break;
		}
	}
	return 0;
}
