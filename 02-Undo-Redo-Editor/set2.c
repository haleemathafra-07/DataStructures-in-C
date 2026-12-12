#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
    char operation;
    char data[501];

}change;
 change undo[50],redo[50];
 char text[501] = "";
 int TOS_U=-1;
 int TOS_R=-1;

void type_word(char word[]);
void delete_characters(int k);
void undo_change();
void redo_change();

int main()
{
    char word[501];
    char choice;
    do
    {
        printf("Enter your choice: \n");
        printf("T-> TYPE WORD \n U-> UNDO \n R-> REDO \n D-> DELETE \n S-> SHOW \n E-> EXIT \n");
        scanf(" %c", &choice);
        switch(choice)
        {
            case 'T':
            case 't':
                    printf("Enter the word to type: ");
                    scanf("%s", word);
                    type_word(word);
                    break;
            case 'U':
            case 'u':
                    undo_change();
                    break;
                   
            case 'R':
            case 'r':
                    redo_change();
                    break;
            case 'D':
            case 'd':
            {
                int k;
                printf("Enter the number of characters to delete: ");
                scanf("%d", &k);
                delete_characters(k);
                break;
            }
            case 'S':
            case 's':
                    printf("\"%s\"\n", text);
                    break;
            case 'E':
            case 'e':
                    printf("Exiting the program.\n");
                    break;
            default:
                    printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 'E' && choice != 'e');
    
    return 0;
}

void type_word(char word[])
{
    int len = strlen(text);
    int word_len = strlen(word);
    int added_len = word_len;

    if (word_len == 0)
    {
        printf("NO WORD TYPED\n");
        return;
    }
//if the word is not the first word, we need to add a space before it
    if (len > 0)
    {
        // Add a space before the word
        added_len++;
    }
    
    if (len + added_len > 500)
    {
        printf("TEXT LIMIT EXCEEDED\n");
        return;
    }
    // If undo stack is full, remove oldest change
    if (TOS_U == 49)
    {
        for (int i = 0; i < 49; i++)
        {
            undo[i] = undo[i + 1];
        }
        TOS_U--;
    }
    TOS_U++;
    // Clear redo stack
    TOS_R = -1;
    
    // Store the operation type
    undo[TOS_U].operation = 'T';

    // Store the word and its space
    if (len == 0)
    {
        strcpy(undo[TOS_U].data, word);
    }
    else
    {
        strcpy(undo[TOS_U].data, " ");
        strcat(undo[TOS_U].data, word);
    }
    // Add the stored change to the actual text
    strcat(text, undo[TOS_U].data);
    printf("\"%s\"\n", text);
}

void delete_characters(int k)
{
    int len = strlen(text);

    if (len == 0 || k <= 0)
    {
        printf("NO CHARACTERS TO DELETE\n");
        return;
    }

    // If k is greater than the text length, delete everything
    if (k > len)
      k = len;

    // If undo stack is full, remove oldest change
    if (TOS_U == 49)
    {
        for (int i = 0; i < 49; i++)
        {
            undo[i] = undo[i + 1];
        }
        TOS_U--;
    }
    TOS_U++;
    // Clear redo stack
    TOS_R = -1;
    undo[TOS_U].operation = 'D';

    // Save deleted characters
    strcpy(undo[TOS_U].data, text + len - k);
    // Remove characters from text
    text[len - k] = '\0';
    printf("\"%s\"\n", text);
}

void undo_change()
{
    if (TOS_U == -1)
    {
        printf("NOTHING TO UNDO\n");
        return;
    }
// Get the last change from the undo stack
    change temp = undo[TOS_U];

    if (temp.operation == 'T')
    {
        text[strlen(text) - strlen(temp.data)] = '\0';
    }
    else if (temp.operation == 'D')
    {
        strcat(text, temp.data);
    }

    TOS_R++;
    redo[TOS_R] = temp;
    TOS_U--;
    printf("\"%s\"\n", text);
}
void redo_change()
{
    if (TOS_R == -1)
    {
        printf("NOTHING TO REDO\n");
        return;
    }

    change temp = redo[TOS_R];

    if (temp.operation == 'T')
    {
        strcat(text, temp.data);
    }
    else if (temp.operation == 'D')
    {
        text[strlen(text) - strlen(temp.data)] = '\0';
    }

    TOS_U++;
    undo[TOS_U] = temp;
    TOS_R--;
    printf("\"%s\"\n", text);
}