#include <ctype.h>
#include <stdio.h>
#include <string.h>

void remove_spaces(char *str) {
    int j = 0;

    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] != ' ' && str[i] != '-' && str[i] != ',' && str[i] != '.') {
            str[j] = str[i];
            j++;
        }
    }

    str[j] = '\0';
}

char *reverse_str(char *str) {
    static char copy[256];
    int end = strlen(str) - 2;

    int j = 0;

    for (int i = end; i >= 0; i--) {
        copy[j] = str[i];
        j++;
    }

    copy[j] = '\n';

    return copy;
}

void remove_accents(char *str) {
    struct {
        const char *accented;
        const char *plain;
    } map[] = {
        {"á", "a"}, {"à", "a"}, {"ã", "a"}, {"â", "a"}, {"é", "e"}, {"ê", "e"},
        {"í", "i"}, {"ó", "o"}, {"ô", "o"}, {"õ", "o"}, {"ú", "u"}, {"Á", "A"},
        {"À", "A"}, {"Ã", "A"}, {"Â", "A"}, {"É", "E"}, {"Ê", "E"}, {"Í", "I"},
        {"Ó", "O"}, {"Ô", "O"}, {"Õ", "O"}, {"Ú", "U"},
    };

    char buffer[256];
    strcpy(buffer, str);

    for (int i = 0; i < sizeof(map) / sizeof(map[0]); i++) {
        char *pos;
        while ((pos = strstr(buffer, map[i].accented))) {
            char temp[256];
            temp[0] = '\0';

            strncat(temp, buffer, pos - buffer);
            strcat(temp, map[i].plain);
            strcat(temp, pos + strlen(map[i].accented));

            strcpy(buffer, temp);
        }
    }

    strcpy(str, buffer);
}

int main() {
    char original_phrase[256];
    char phrase[256];

    printf("Insira uma frase:\n");
    fgets(phrase, sizeof(phrase), stdin);

    strcpy(original_phrase, phrase);

    for (int i = 0; phrase[i] != '\0'; i++) {
        phrase[i] = tolower(phrase[i]);
    }

    remove_accents(phrase);
    remove_spaces(phrase);
    char *reversed = reverse_str(phrase);

    for (int i = 0; phrase[i] != '\0'; i++) {
        if (phrase[i] != reversed[i]) {
            printf("A frase inserida não é um palindromo.\n");
            return 1;
        }
    }

    printf("\nA frase seguinte é um palindromo: %s\n", original_phrase);

    return 0;
}
