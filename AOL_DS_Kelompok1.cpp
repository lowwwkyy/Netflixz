#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Netflixz MEMBERSHIP

struct node {
	char id[10];
	char name[35];
	int age;
	char plan[15];
	char payment[15];
	char duration[15];
	
	int height;
	node* left;
	node* right;
} *root = NULL;

int totalnum = 1;

bool foundplan = false;
bool foundid = false;
bool deletefound = false;

node* createnode(char id[], char name[], int age, char plan[], char payment[], char duration[])
{
	node* newnode = (node*) malloc (sizeof(node));
	strcpy(newnode->id, id);
	strcpy(newnode->name, name);
	strcpy(newnode->plan, plan);
	strcpy(newnode->payment, payment);
	strcpy(newnode->duration, duration);
	newnode->age = age;
	
	newnode->height = 1;
	newnode->left = newnode->right = NULL;
	
	return newnode;
}

bool validatename(char name[])
{
	int len = strlen(name);
	if(len > 50)
	{
		return false;
	}
	if(len < 5)
	{
		return false;
	}
	return true;
}

int max(int a, int b)
{
	if (a > b)
	{
		return a;
	}
	return b;
}

int getheight(node* curr)
{
	if(curr == NULL)
	{
		return 0;
	}
	return curr->height;
}

int setheight(node* curr)
{
	return max(getheight(curr->left), getheight(curr->right)) + 1;
}

int getbalancefactor(node* curr)
{
	return getheight(curr->left) - getheight(curr->right);
}

node* rotateleft(node* x)
{
	node* y = x->right;
	node* z = y->left;
	
	x->right = z;
	y->left = x;
	
	x->height = setheight(x);
	y->height = setheight(y);
	
	return y;
}

node* rotateright(node* x)
{
	node* y = x->left;
	node* z = y->right;
	
	x->left = z;
	y->right = x;
	
	x->height = setheight(x);
	y->height = setheight(y);
	
	return y;
}


node* insertnode(node* curr, char id[], char name[], int age, char plan[], char duration[], char payment[])
{
	if(curr == NULL)
	{
		return createnode(id, name, age, plan, payment, duration);
	}
	
	if (strcmp(id, curr->id) < 0)
	{
		curr->left = insertnode(curr->left, id, name, age, plan, duration, payment);
	}
	else if (strcmp(id, curr->id) > 0)
	{
		curr->right = insertnode(curr->right, id, name, age, plan, duration, payment);
	}
	
	curr->height = setheight(curr);
	
	int bf = getbalancefactor(curr);
	
	if (bf > 1)
	{
		if(strcmp(id, curr->left->id) < 0)
		{
			curr = rotateright(curr);
		}
		else
		{
			curr->left = rotateleft(curr->left);
			curr = rotateright(curr);
		}
	}
	else if (bf < -1)
	{
		if(strcmp(id, curr->right->id) > 0)
		{
			curr = rotateleft(curr);
		}
		else
		{
			curr->right = rotateright(curr->right);
			curr = rotateleft(curr);
		}
	}
	
	return curr;
}

void insertmenu()
{
	system("cls");
	char id[10];
	char name[35];
	int age;
	char plan[15];
	char payment[15];
	char duration[15];
	
	printf("========================================\n");
	printf("====                                ====\n");
	printf("==    NETFLIXZ MEMBERSHIP DATABASE    ==\n");
	printf("====                                ====\n");
	printf("========================================\n\n");
	printf("Insert new data into the database\n");
	printf("----------------------------------------\n");
	do
	{
		printf("Enter Full Name [5-30]: ");
		gets(name);
	}
	while (!validatename(name));
	
	do
	{
		printf("Enter age [Minimum 18 years old]: ");
		scanf("%d", &age); getchar();
	}
	while (age < 18);
	
	do
	{
		printf("Enter subscription Plan [ Student | Basic | Plus | Flagship ]: ");
		gets(plan);
	}
	while (	strcmp(plan, "Student")  != 0 &&
			strcmp(plan, "Basic")    != 0 &&
			strcmp(plan, "Plus")     != 0 &&
			strcmp(plan, "Flagship") != 0);
	
	do
	{
		printf("Enter plan duration [ 7 Days | 1 Month | 3 Months | 6 Months | 1 Year ]: ");
		gets(duration);
	}
	while (	strcmp(duration, "7 Days")   != 0 &&
			strcmp(duration, "1 Month")  != 0 &&
			strcmp(duration, "3 Months") != 0 &&
			strcmp(duration, "6 Months") != 0 &&
			strcmp(duration, "1 Year")   != 0);
	
	do
	{
		printf("Enter Payment Type [ Debit | Credit | E-Wallet ]: ");
		gets(payment);
	}
	while (	strcmp(payment, "Debit")    != 0 &&
			strcmp(payment, "Credit")   != 0 &&
			strcmp(payment, "E-Wallet") != 0);
	
	sprintf(id, "%c%03d", plan[0], totalnum);
	
	root = insertnode(root, id, name, age, plan, duration, payment);
    printf("----------------------------------------\n");
	printf("Data Successfully inserted into database\n");
	printf("----------------------------------------\n");
	totalnum++;
	system("pause");
	
}

void printrow(node* curr)
{
	printf("| %-6s | %-30s | %-5d | %-15s | %-15s | %-10s |\n", curr->id, curr->name, curr->age, curr->plan, curr->duration, curr->payment);
	printf("----------------------------------------------------------------------------------------------------\n");
}

void viewplan(node* curr, char plan[])
{
	if (curr == NULL)
	{
		return;
	}
	viewplan(curr->left, plan);
	if(strcmp(curr->plan, plan) == 0)
	{
		printrow(curr);
		foundplan = true;
	}
	viewplan(curr->right, plan);
}

void searchid(node* curr, char id[])
{
	if (curr == NULL)
	{
		return;
	}
	searchid(curr->left, id);
	if (strcmp(curr->id, id) == 0)
	{
		printrow(curr);
		foundid = true;
		return;
	}
	searchid(curr->right, id);
}



void viewnode(node* curr, int mode)
{
	if (curr == NULL)
	{
		return;
	}
	
	if(mode == 1)
	{
		viewnode(curr->left, mode);
		printrow(curr);
		viewnode(curr->right, mode);
	}
	else if(mode == 2)
	{
		char plan[15];
		do
		{
			printf("Enter subscription Plan [ Student | Basic | Plus | Flagship ]: ");
			gets(plan);
		}
		while (	strcmp(plan, "Student")  != 0 &&
				strcmp(plan, "Basic")    != 0 &&
				strcmp(plan, "Plus")     != 0 &&
				strcmp(plan, "Flagship") != 0);
		printf("| %-6s | %-30s | %-5s | %-15s | %-15s | %-10s |\n", "ID", "Name", "Age", "Plan", "Duration", "Payment");
		printf("----------------------------------------------------------------------------------------------------\n");
		viewplan(root, plan);
		if (!foundplan)
		{
			printf("Data not found!\n");	
			printf("----------------------------------------------------------------------------------------------------\n");		
		}
		else
		{
			foundplan = false;
		}
	}
	else if(mode == 3)
	{
		char id[15];
		printf("Enter ID: ");
		gets(id);
		printf("| %-6s | %-30s | %-5s | %-15s | %-15s | %-10s |\n", "ID", "Name", "Age", "Plan", "Duration", "Payment");
		printf("----------------------------------------------------------------------------------------------------\n");
		searchid(root, id);
		if (!foundid)
		{	
			printf("Data not found!\n");	
			printf("----------------------------------------------------------------------------------------------------\n");
		}
		else
		{
			foundid = false;
		}
	}
}

void viewmenu()
{
	if (root == NULL)
	{
		system("cls");
		printf("========================================\n");
		printf("====                                ====\n");
		printf("==    NETFLIXZ MEMBERSHIP DATABASE    ==\n");
		printf("====                                ====\n");
		printf("========================================\n\n");
		printf("There is no data\n");
		printf("----------------------------------------------\n");
		system("pause");
		return;
	}
	
	int option = -1;
	while(option != -4)
	{
		system("cls");
		printf("========================================\n");
		printf("====                                ====\n");
		printf("==    NETFLIXZ MEMBERSHIP DATABASE    ==\n");
		printf("====                                ====\n");
		printf("========================================\n\n");
		printf("What type of viewing would you like to do?\n");
		printf("----------------------------------------------\n");
		printf("1. View In Order (View All Data)\n");
		printf("2. View Based on plan (View Certain Data)\n");
		printf("3. View Spesific (Search)\n");
		printf("4. Return\n");
		printf(">> ");
		scanf("%x", &option); getchar();
		
		switch (option)
		{
			case 1:
				printf("| %-6s | %-30s | %-5s | %-15s | %-15s | %-10s |\n", "ID", "Name", "Age", "Plan", "Duration", "Payment");
				printf("----------------------------------------------------------------------------------------------------\n");
				viewnode(root, 1);
				system("pause");
				break;
			case 2:
				
				viewnode(root, 2);
				system("pause");
				break;
			case 3:
				viewnode(root, 3);
				system("pause");
				break;
			case 4:
				return;
			default:
				printf("Invalid Option\n");
				break;
		}
	}
}

node* deletenode(node* curr, char id[])
{
	if (curr == NULL)
	{
		return NULL;
	}
	
	if (strcmp(id, curr->id) < 0)
	{
		curr->left = deletenode(curr->left, id);
	}
	else if (strcmp(id, curr->id) > 0)
	{
		curr->right = deletenode(curr->right, id);
	}
	else
	{
		deletefound = true;
		
		if (curr->left == NULL && curr->right == NULL)
		{
			free(curr);
			return NULL;
		}
		
		if (curr->left == NULL)
		{
			node* temp = curr->right;
			free (curr);
			return temp;
		}
		else if (curr->right == NULL)
		{
			node* temp = curr->left;
			free (curr);
			return temp;
		}
		
		node* is = curr->right;
		while(is->left != NULL)
		{
			is = is->left;
		}
		
		strcpy(curr->id, is->id);
		strcpy(curr->name, is->name);
		strcpy(curr->plan, is->plan);
		strcpy(curr->payment, is->payment);
		strcpy(curr->duration, is->duration);
		curr->age = is->age;
		
		curr->right = deletenode(curr->right, is->id);
	}
	
	curr->height = setheight (curr);
	
	int bf = getbalancefactor (curr);
	
	if (bf > 1)
	{
		if(getbalancefactor(curr->left) >= 0)
		{
			curr = rotateright(curr);
		}
		else
		{
			curr->left = rotateleft(curr->left);
			curr = rotateright(curr);
		}
	}
	else if (bf < -1)
	{
		if(getbalancefactor(curr->right) <= 0)
		{
			curr = rotateleft(curr);
		}
		else
		{
			curr->right = rotateright(curr->right);
			curr = rotateleft(curr);
		}
	}
	
	return curr;
}

void deletemenu()
{
	if (root == NULL)
	{
		system("cls");
		printf("========================================\n");
		printf("====                                ====\n");
		printf("==    NETFLIXZ MEMBERSHIP DATABASE    ==\n");
		printf("====                                ====\n");
		printf("========================================\n\n");
		printf("There is no data\n");
		printf("----------------------------------------------\n");
		system("pause");
		return;
	}
	
	system("cls");
	printf("========================================\n");
	printf("====                                ====\n");
	printf("==    NETFLIXZ MEMBERSHIP DATABASE    ==\n");
	printf("====                                ====\n");
	printf("========================================\n\n");
	printf("DELETE MENU\n");
	printf("----------------------------------------------\n");
	viewnode(root, 1);
	printf("Input ID to delete: ");
	char id[15];
	gets(id);
	
	root = deletenode(root, id);
	
	if(deletefound)
	{
		printf("Data Deleted Successfully From Database!\n");
		deletefound = false;
		system("pause");
	}
	else
	{
		printf("Data not found\n");
		system("pause");
	}	
}

int main(void) 
{
	int option = -1;
	while(option != 5)
	{
		system("cls");
		printf("========================================\n");
		printf("====                                ====\n");
		printf("==    NETFLIXZ MEMBERSHIP DATABASE    ==\n");
		printf("====                                ====\n");
		printf("========================================\n\n");
		printf("Welcome back, what would you like to do today?\n");
		printf("----------------------------------------------\n");
		printf("1. View Database\n");
		printf("2. Insert new membership data\n");
		printf("3. Delete membership data\n");
		printf("4. Exit\n");
		printf(">> ");
		scanf("%x", &option); getchar();
		
		switch (option)
		{
			case 1:
				viewmenu();
				break;
			case 2:
				insertmenu();
				break;
			case 3:
				deletemenu();
				break;
			case 4:
				printf("Thank you\n");
				exit(0);
			default:
				printf("Invalid Option\n");
				break;
		}
	}
}
