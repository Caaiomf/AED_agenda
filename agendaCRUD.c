#include<stdio.h>
#include<string.h>
#include<windows.h>
#include<ctype.h>
typedef struct{
	int d,m,a;
}DATA;
typedef struct{
	char nome[60],fone[15],email[40];
	DATA aniv;
}CONTATO;
int menu()
{
	int opcao;
	printf("\n1- Inserir: ");
	printf("\n2- Exibir: ");
	printf("\n3- Alterar: ");
	printf("\n4- Excluir: ");
	printf("\n5- Ordenar: ");
	printf("\n6- Sair: ");
	printf("\nInforme a opcao: ");
	scanf("%d",&opcao);
	return opcao;
}
int busca(FILE *arquivo,char nome[])
{
	
	CONTATO ctt;
	rewind(arquivo);
	if(!feof(arquivo)){
		fread(&ctt,sizeof(CONTATO),1,arquivo);
		while(!feof(arquivo) && stricmp(nome,ctt.nome)!=0)
		{
			fread(&ctt,sizeof(CONTATO),1,arquivo);
		}
		if(stricmp(nome,ctt.nome) == 0)
		  return(ftell(arquivo)-sizeof(CONTATO));	
	}
	return -1;  
}
void inserir()
{
	FILE *arquivo;
	CONTATO ctt;
	int pos;
	arquivo=fopen("agenda.bin","ab+");
	if(arquivo==NULL)
      printf("Erro no Arquivo");
	else
	{
		do{
			system("cls");
			printf("\nNome: "); fflush(stdin);
			gets(ctt.nome);
			pos=busca(arquivo,ctt.nome);
			if(pos==-1)
			{
				printf("\nTelefone: "); fflush(stdin);
				gets(ctt.fone);
				printf("\nE-mail: "); fflush(stdin);
				gets(ctt.email);
				printf("\nAniversario dd mm aaaa: ");
				scanf("%d%d%d",&ctt.aniv.d,&ctt.aniv.m,&ctt.aniv.a);
				fwrite(&ctt,sizeof(CONTATO),1,arquivo);
			}
			else{
				fseek(arquivo,pos,0);
				fread(&ctt,sizeof(CONTATO),1,arquivo);
				printf("\n%sO contato ja esta cadastrado",ctt.nome);
			}
				printf("\nDeseja continuar S/N? ");
		}while(toupper(getche())=='S');
		fclose(arquivo);
	}  	
}
void exibir()
{
	FILE *arquivo;
	CONTATO ctt;
	arquivo=fopen("agenda.bin","rb");
	if(arquivo==NULL)
	  printf("Erro no arquivo");
	else
	{
		system("cls");
		while(fread(&ctt, sizeof(CONTATO),1,arquivo)==1)
		{
			printf("\nNome: %s",ctt.nome);
			printf("\nTelefone: %s",ctt.fone);
			printf("\nE-mail: %s",ctt.email);
			printf("\nAniversario: %d/%d/%d",ctt.aniv.d,ctt.aniv.m,ctt.aniv.a);
			printf("\n_______________\n");
		}
		fclose(arquivo);
	}  
	system("pause");
	system("cls");
}
void alterar()
{
	FILE *arquivo;
	CONTATO ctt;
	int pos,op;
	arquivo=fopen("agenda.bin","rb+");
	if(arquivo==NULL)
	  printf("Erro no arquivo");
	else
	{
		printf("Alterar os dados do nome: "); fflush(stdin);
		gets(ctt.nome);
		while(stricmp(ctt.nome,"\0")!=0)
		{
			pos=busca(arquivo,ctt.nome);
			if(pos==-1)
			  printf("Contato nao encontrado\n");
			else
			{
				fseek(arquivo,pos,0);
				fread(&ctt,sizeof(CONTATO),1,arquivo);
				printf("\n-------------------");
				printf("\nNome: %s",ctt.nome);
				printf("\nTelefone %s",ctt.fone);
				printf("\nE-mail %s",ctt.email);
				printf("\nDeseja alterar 1 - Telefone ou 2 - E-mail? ");
				scanf("%d",&op);
				if(op==1)
				{
					printf("\nNovo Telefone: "); fflush(stdin);
					gets(ctt.fone);
					fseek(arquivo,pos,0);
					fwrite(&ctt,sizeof(CONTATO),1,arquivo);
					system("pause");
					system("cls");
				}
				if(op==2)
				{
					printf("\nNovo E-mail: "); fflush(stdin);
					gets(ctt.email);
					fseek(arquivo,pos,0);
					fwrite(&ctt,sizeof(CONTATO),1,arquivo);
					system("pause");
					system("cls");
			   }
			}
			printf("\nQual nome para alterar: "); fflush(stdin);
			gets(ctt.nome);
		}
	} 
	fclose(arquivo);
}
void ordenar()
{
	FILE *arquivo;
	CONTATO ctt,ctti;
	int i, qtde=0;
	arquivo=fopen("agenda.bin","rb+");
	if(arquivo==NULL)
		printf("Erro no arquivo");
	else
	{
		fseek(arquivo,0,2);
		qtde=ftell(arquivo)/sizeof(CONTATO);
		while(qtde>1)
		{
			for(i=0;i<qtde-1;i++)
			{
				fseek(arquivo,i*sizeof(CONTATO),0);
				fread(&ctt,sizeof(CONTATO),1,arquivo);
				fseek(arquivo,(i+1)*sizeof(CONTATO),0);
				fread(&ctti,sizeof(CONTATO),1,arquivo);
				if(strcmp(ctt.nome,ctti.nome)>0)
				{
					fseek(arquivo,i*sizeof(CONTATO),0);
					fwrite(&ctti.nome,sizeof(CONTATO),1,arquivo);
					fseek(arquivo,(i+1)*sizeof(CONTATO),0);
					fwrite(&ctt.nome,sizeof(CONTATO),1,arquivo);
					
				}
			}
			qtde--;
		}
	}
	fclose(arquivo);
	printf("\nArquivo Ordenado.");
	system("pause");
}
void excluir()
{
	FILE *arquivo;
	CONTATO ctt;
	int pos;
	char nome[30];
	arquivo=fopen("agenda.bin","rb");
	if(arquivo == NULL)
	  printf("Erro na abertura do arquivo");
	else
	{
		system("cls");
		printf("Informe o nome do contato a excluir: "); fflush(stdin);
		gets(nome);
		if(strcmp(nome,"\0")!=0)
		{
			pos=busca(arquivo,nome);
			if(pos== -1)
			  printf("Registro nao encontrado");
			else
			{
				fseek(arquivo,pos,0);
				fread(&ctt,sizeof(CONTATO),1,arquivo);
				printf("\nNome: %s",ctt.nome);
				printf("\nFone: %s",ctt.fone);
				printf("\nAniversario: %d/%d/%d",ctt.aniv.d,ctt.aniv.m,ctt.aniv.a);
				printf("\nE-mail: %s",ctt.email);
				printf("\n____________\n");
				printf("\nDeseja excluir? s/n? ");
				if(toupper(getche())=='S');
				{
					FILE *temp;
					temp=fopen("auxiliar.bin","wb");
					rewind(arquivo);
					fread(&ctt,sizeof(CONTATO),1,arquivo);
					while(!feof(arquivo))
					{
						if(strcmp(nome,ctt.nome)!=0)
						   fwrite(&ctt,sizeof(CONTATO),1,temp);
						fread(&ctt,sizeof(CONTATO),1,arquivo);   
					}
					fclose(arquivo);
					fclose(temp);
					remove("agenda.bin");
					rename("auxiliar.bin","agenda.bin");
				}
				
			}  
		}
	} 
	fclose(arquivo);
	getch(); 
}
main()
{
	int opc;
	do{
		opc=menu();
		switch(opc)
		{
			case 1:inserir();
			     break;
			case 2:exibir();     
			     break;
		    case 3: alterar();
			     break;
		    case 4:excluir();
			     break;
			case 5:ordenar();
			     break;     
			case 6:printf("Encerrando a agenda...");
			     break;
			default:printf("Opcao invalida.");	 		 	     
		}
	}while(opc!=6);
}
