/*Name : Berjin singh
 Roll No: 26012_006*/
 
#include "apc.h"

int neg_flag = 0;			//1 when the final result has to be printed with a '-' sign

int main(int argc, char *argv[])
{
    Dlist *head1 = NULL, *tail1 = NULL;
    Dlist *head2 = NULL, *tail2 = NULL;
    Dlist *headR = NULL, *tailR = NULL;

    char operator;
    int sign1, sign2;
    int result, status = SUCCESS;

    if (argc != 4)
    {
        fprintf(stderr, "Invalid number of arguments passed.\n");
        return FAILURE;
    }

    if (strcmp(argv[2], "+") != 0 &&
        strcmp(argv[2], "-") != 0 &&
        strcmp(argv[2], "x") != 0 &&
        strcmp(argv[2], "/") != 0)
    {
        fprintf(stderr, "Invalid operator is passed.\n");
        return FAILURE;
    }

    if (validate_input(argv[1]) != SUCCESS ||
        validate_input(argv[3]) != SUCCESS)
    {
        fprintf(stderr, "Invalid operands are passed.\n");
        return FAILURE;
    }

    sign1 = get_sign(argv[1]);				//read the signs before they are dropped from the lists
    sign2 = get_sign(argv[3]);

    if (insert_args(&head1, &tail1, &head2, &tail2,
                    argv[1], argv[3]) != SUCCESS)
    {
        fprintf(stderr, "Inserting arguments into list failed.\n");
        return FAILURE;
    }

    operator = argv[2][0];

    neg_flag = 0;

    switch (operator)
    {
        case '-':
            sign2 = !sign2;					//a - b  ==  a + (-b)
            /* fall through */
        case '+':
            if (sign1 == sign2)				//same sign: add the magnitudes, keep the sign
            {
                neg_flag = sign1;
                status = addition(&head1, &tail1, &head2, &tail2, &headR);
            }
            else							//different signs: subtract smaller from bigger
            {
                result = compare_lists(head1, head2);

                if (result == 0)
                {
                    neg_flag = 0;
                    status = insert_at_first(&headR, &tailR, 0);
                }
                else if (result > 0)
                {
                    neg_flag = sign1;
                    status = subtraction(&head1, &tail1, &head2, &tail2, &headR);
                }
                else
                {
                    neg_flag = sign2;
                    status = subtraction(&head2, &tail2, &head1, &tail1, &headR);
                }
            }
            if (status != SUCCESS)
                fprintf(stderr, "%s failed.\n", (argv[2][0] == '+') ? "Addition" : "Subtraction");
            break;

        case 'x':
            neg_flag = sign1 ^ sign2;			//different signs give a negative result
            status = multiplication(&head1, &tail1, &head2, &tail2, &headR);
            if (status != SUCCESS)
                fprintf(stderr, "Multiplication failed.\n");
            break;

        case '/':
            neg_flag = sign1 ^ sign2;
            status = division(&head1, &tail1, &head2, &tail2, &headR);
            if (status != SUCCESS)
                fprintf(stderr, "Division failed.\n");
            break;

        default:
            fprintf(stderr, "Invalid operator.\n");
            status = FAILURE;
    }

    if (status == SUCCESS)
    {
        if (is_zero(headR))					//never print -0
            neg_flag = 0;

        printf("Result: ");
        if (neg_flag)
            printf("-");
        print_list(headR);
    }

    free_all(&head1, &tail1);
    free_all(&head2, &tail2);
    free_all(&headR, &tailR);

    return status;
}
