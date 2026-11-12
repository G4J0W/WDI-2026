#include <stdio.h>
#define ROZMIAR 5

int stack[ROZMIAR];
int queue[ROZMIAR];

int index_stack = -1;
int index_queue = -1;

void push_stack(int x);
void pop_stack();
void display_stack();

void push_queue(int x);
void pop_queue();
void display_queue();

int main()
{
	int choice;
	int operation;
	int x;

	do
	{
		printf("\n--- MAIN MENU ---\n");
		printf("1. LIFO (Stack)\n");
		printf("2. FIFO (Queue)\n");
		printf("0. Exit\n");
		printf("Choose: ");
		scanf("%d", &choice);

		switch (choice)
		{
			case 1:
				printf("\n--- LIFO ---\n");
				printf("1. Push\n");
				printf("2. Pop\n");
				printf("3. Display\n");
				printf("Choose operation: ");
				scanf("%d", &operation);

				switch (operation)
				{
					case 1:
						printf("Enter number: ");
						scanf("%d", &x);
						push_stack(x);
						break;

					case 2:
						pop_stack();
						break;

					case 3:
						display_stack();
						break;

					default:
						printf("Wrong option\n");
				}
				break;

			case 2:
				printf("\n--- FIFO ---\n");
				printf("1. Push\n");
				printf("2. Pop\n");
				printf("3. Display\n");
				printf("Choose operation: ");
				scanf("%d", &operation);

				switch (operation)
				{
					case 1:
						printf("Enter number: ");
						scanf("%d", &x);
						push_queue(x);
						break;

					case 2:
						pop_queue();
						break;

					case 3:
						display_queue();
						break;

					default:
						printf("Wrong option\n");
				}
				break;

			case 0:
				break;

			default:
				printf("Wrong option\n");
		}

	} while (choice != 0);

	return 0;
}

/* LIFO STACK */

void push_stack(int x)
{
	if(index_stack>=ROZMIAR-1)
	{
		printf("Out of index\n");
		return;
	}
	index_stack++;
	stack[index_stack] = x;
	printf("Added %d to the stack\n",x);
}

void pop_stack()
{
	if(index_stack<0)
	{	
		printf("The stack is EMPTY\n");
		return;
	}

	/* nie usuwam jakby wartosci ale w teorii nie mozna sie do niej dostac poprzez index */
	index_stack--;
	printf("The stack has been popped");
}

void display_stack()
{
	int i;
	for (i = 0; i <= index_stack; i++)
	{
		printf("[%d] ", stack[i]);
	}
	printf("\n");
}

/* FIFO QUEUE */

void push_queue(int x)
{
	if (index_queue >= ROZMIAR - 1)
	{
		printf("Queue is FULL\n");
		return;
	}

	index_queue++;
	queue[index_queue] = x;

	printf("Added %d to the queue\n", x);
}

void pop_queue()
{
	int i;

	if (index_queue < 0)
	{
		printf("The queue is EMPTY\n");
		return;
	}

	printf("Removed %d from the queue\n", queue[0]);

	for (i = 0; i < index_queue; i++)
	{
		queue[i] = queue[i + 1];
	}

	index_queue--;
}

void display_queue()
{
	int i;

	for (i = 0; i <= index_queue; i++)
	{
		printf("[%d] ", queue[i]);
	}

	printf("\n");
}
