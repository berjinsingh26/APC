#ifndef APC_H
#define APC_H
#define SUCCESS 0
#define FAILURE -1
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

typedef int data_t;
typedef struct node
{
	struct node *prev;
	data_t data;
	struct node *next;
}Dlist;

/* Sign flag: 1 -> result is negative, 0 -> result is positive */
extern int neg_flag;


int validate_input(char*);
int get_sign(char *argv);
int insert_args(Dlist **,Dlist **,Dlist **,Dlist **,char*,char *);
int insert_at_last(Dlist **head,Dlist **tail,char *argv);
int insert_at_first(Dlist **head,Dlist **tail,int data);
int insert_data_at_last(Dlist **head,Dlist **tail,int data);
void free_all(Dlist **head,Dlist **tail);
void free_first(Dlist **head);
void remove_leading_zeros(Dlist **head);
Dlist *get_tail(Dlist *head);
int is_zero(Dlist *head);
void print_list(Dlist *headr);
int addition(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR);
int subtraction(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR);
int compare_lists(Dlist *head1, Dlist *head2);
int multiplication(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR);
int division(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2,Dlist **headR);
int check_node(Dlist **head1, Dlist **head2);
#endif
