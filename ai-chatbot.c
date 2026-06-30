#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_TEXT 100

typedef struct Node {
    char question[MAX_TEXT];
    char answer[MAX_TEXT];
    struct Node* next;
} Node;

Node* addKnowledge(Node* head, char* question, char* answer);
char* searchAnswer(Node* head, char* question);
void saveToFile(Node* head);
Node* loadFromFile(void);

void toLowerCase(char *str)
{
    while (*str)
    {
        *str = tolower((unsigned char)*str);
        str++;
    }
}
int main(void)
{
    Node* chatbotMemory = loadFromFile();
    char userQuestion[MAX_TEXT], userAnswer[MAX_TEXT];
    printf("AI Chatbot with Persistent Memory\n");
    printf("Type 'exit' to quit.\n\n");
    while (1)
    {
        printf("You: ");
        fgets(userQuestion, sizeof(userQuestion), stdin);
        userQuestion[strcspn(userQuestion, "\n")] = '\0';
        toLowerCase(userQuestion);
        if (strcmp(userQuestion, "exit") == 0)
        {
            saveToFile(chatbotMemory);
            printf("Chatbot: Memory saved! Goodbye!\n");
            break;
        }

        char* response = searchAnswer(chatbotMemory, userQuestion);

        if (response)
        {
            printf("Chatbot: %s\n", response);
        }
        else
        {
            printf("Chatbot: I don't know the answer. Can you teach me? (yes/no)\n");

            char choice[10];
            fgets(choice, sizeof(choice), stdin);
            choice[strcspn(choice, "\n")] = '\0';

            if (strcmp(choice, "yes") == 0)
            {
                printf("Enter the correct answer: ");

                fgets(userAnswer, sizeof(userAnswer), stdin);
                userAnswer[strcspn(userAnswer, "\n")] = '\0';

                chatbotMemory = addKnowledge(chatbotMemory, userQuestion, userAnswer);

                printf("Chatbot: Thanks! I have learned something new.\n");
            }
            else
            {
                printf("Chatbot: Okay, maybe next time!\n");
            }
        }
    }

    Node* temp = chatbotMemory;

    while (temp != NULL)
    {
        Node* next = temp->next;
        free(temp);
        temp = next;
    }

    return 0;
}

Node* addKnowledge(Node* head, char* question, char* answer)
{
    Node* newNode = (Node*)malloc(sizeof(Node));

    if (!newNode)
    {
        fprintf(stderr, "Error: Out of memory\n");
        return head;
    }

    toLowerCase(question);
    strcpy(newNode->question, question);
    strcpy(newNode->answer, answer);

    newNode->next = head;

    return newNode;
}

char* searchAnswer(Node* head, char* question)
{
    Node* temp = head;

    while (temp != NULL)
    {
        if (strcmp(temp->question, question) == 0)
        {
            return temp->answer;
        }

        temp = temp->next;
    }

    return NULL;
}

void saveToFile(Node* head)
{
    FILE* file = fopen("chatbot_memory.txt", "w");

    if (!file)
    {
        fprintf(stderr, "Error: Unable to open file\n");
        return;
    }

    Node* temp = head;

    while (temp != NULL)
    {
        fprintf(file, "%s|%s\n", temp->question, temp->answer);
        temp = temp->next;
    }

    fclose(file);
}

Node* loadFromFile(void)
{
    FILE* file = fopen("chatbot_memory.txt", "r");

    if (!file)
    {
        return NULL;
    }

    Node* head = NULL;

    char question[MAX_TEXT];
    char answer[MAX_TEXT];

    while (fscanf(file, "%99[^|]|%99[^\n]\n", question, answer) == 2)
    {
        toLowerCase(question);
        Node* newNode = (Node*)malloc(sizeof(Node));

        if (!newNode)
        {
            fprintf(stderr, "Error: Out of memory\n");
            fclose(file);
            return head;
        }

        strcpy(newNode->question, question);
        strcpy(newNode->answer, answer);

        newNode->next = head;
        head = newNode;
    }

    fclose(file);

    return head;
}