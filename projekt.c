#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TREE_HT 100

struct MinHeapNode {
    char data;
    unsigned freq;
    struct MinHeapNode *left, *right;
};

struct MinHeap {
    unsigned size;
    unsigned capacity;
    struct MinHeapNode** array;
};

struct MinHeapNode* newNode(char data, unsigned freq) {
    struct MinHeapNode* temp = (struct MinHeapNode*)malloc(sizeof(struct MinHeapNode));
    temp->left = temp->right = NULL;
    temp->data = data;
    temp->freq = freq;
    return temp;
}

struct MinHeap* createMinHeap(unsigned capacity) {
    struct MinHeap* minHeap = (struct MinHeap*)malloc(sizeof(struct MinHeap));
    minHeap->size = 0;
    minHeap->capacity = capacity;
    minHeap->array = (struct MinHeapNode**)malloc(minHeap->capacity * sizeof(struct MinHeapNode*));
    return minHeap;
}

void swapMinHeapNode(struct MinHeapNode** a, struct MinHeapNode** b) {
    struct MinHeapNode* t = *a;
    *a = *b;
    *b = t;
}

void minHeapify(struct MinHeap* minHeap, int idx) {
    int smallest = idx;
    int left = 2 * idx + 1;
    int right = 2 * idx + 2;

    if (left < minHeap->size && minHeap->array[left]->freq < minHeap->array[smallest]->freq)
        smallest = left;

    if (right < minHeap->size && minHeap->array[right]->freq < minHeap->array[smallest]->freq)
        smallest = right;

    if (smallest != idx) {
        swapMinHeapNode(&minHeap->array[smallest], &minHeap->array[idx]);
        minHeapify(minHeap, smallest);
    }
}

int isSizeOne(struct MinHeap* minHeap) {
    return (minHeap->size == 1);
}

struct MinHeapNode* extractMin(struct MinHeap* minHeap) {
    struct MinHeapNode* temp = minHeap->array[0];
    minHeap->array[0] = minHeap->array[minHeap->size - 1];
    --minHeap->size;
    minHeapify(minHeap, 0);
    return temp;
}

void insertMinHeap(struct MinHeap* minHeap, struct MinHeapNode* minHeapNode) {
    ++minHeap->size;
    int i = minHeap->size - 1;
    while (i && minHeapNode->freq < minHeap->array[(i - 1) / 2]->freq) {
        minHeap->array[i] = minHeap->array[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    minHeap->array[i] = minHeapNode;
}

void buildMinHeap(struct MinHeap* minHeap) {
    int n = minHeap->size - 1;
    int i;
    for (i = (n - 1) / 2; i >= 0; --i)
        minHeapify(minHeap, i);
}

void decreaseKey(struct MinHeap* minHeap, char data, unsigned newFreq) {
    int i;
    for (i = 0; i < minHeap->size; i++) {
        if (minHeap->array[i]->data == data) {
            minHeap->array[i]->freq = newFreq;
            break;
        }
    }
    if (i == minHeap->size) return; 

    while (i && minHeap->array[i]->freq < minHeap->array[(i - 1) / 2]->freq) {
        swapMinHeapNode(&minHeap->array[i], &minHeap->array[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

void printHeap(struct MinHeap* minHeap) {
    printf("\n [ Wynik ] Aktualna zawartosc kolejki:\n");
    printf(" ----------------------------------------\n");
    if (minHeap->size == 0) {
        printf(" (Kolejka jest pusta)\n");
    } else {
        for (int i = 0; i < minHeap->size; i++) {
            printf(" Znak: '%c' | Priorytet: %d\n", minHeap->array[i]->data, minHeap->array[i]->freq);
        }
    }
    printf(" ----------------------------------------\n");
}

int isLeaf(struct MinHeapNode* root) {
    return !(root->left) && !(root->right);
}

struct MinHeap* createAndBuildMinHeap(char data[], int freq[], int size) {
    struct MinHeap* minHeap = createMinHeap(size);
    for (int i = 0; i < size; ++i)
        minHeap->array[i] = newNode(data[i], freq[i]);
    minHeap->size = size;
    buildMinHeap(minHeap);
    return minHeap;
}

struct MinHeapNode* buildHuffmanTree(char data[], int freq[], int size) {
    struct MinHeapNode *left, *right, *top;
    struct MinHeap* minHeap = createAndBuildMinHeap(data, freq, size);
    while (!isSizeOne(minHeap)) {
        left = extractMin(minHeap);
        right = extractMin(minHeap);
        top = newNode('$', left->freq + right->freq);
        top->left = left;
        top->right = right;
        insertMinHeap(minHeap, top);
    }
    return extractMin(minHeap);
}

void storeCodes(struct MinHeapNode* root, int arr[], int top, char codes[256][MAX_TREE_HT]) {
    if (root->left) {
        arr[top] = 0;
        storeCodes(root->left, arr, top + 1, codes);
    }
    if (root->right) {
        arr[top] = 1;
        storeCodes(root->right, arr, top + 1, codes);
    }
    if (isLeaf(root)) {
        int i;
        for (i = 0; i < top; ++i) {
            codes[(unsigned char)root->data][i] = arr[i] + '0';
        }
        codes[(unsigned char)root->data][top] = '\0';
    }
}

void huffmanCompression(char* inputFile, char* outputFile) {
    FILE *in = fopen(inputFile, "rb");
    if (!in) {
        printf("\n [!] Blad: Nie mozna otworzyc pliku wejsciowego: %s\n", inputFile);
        return;
    }

    int freq[256] = {0};
    int ch_int;
    long totalChars = 0;
    while ((ch_int = fgetc(in)) != EOF) {
        freq[(unsigned char)ch_int]++;
        totalChars++;
    }
    fclose(in);

    char data[256];
    int freqArr[256];
    int size = 0;
    for (int i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            data[size] = (char)i;
            freqArr[size] = freq[i];
            size++;
        }
    }

    if (size == 0) {
        printf("\n [!] Plik wejsciowy jest pusty.\n");
        return;
    }

    struct MinHeapNode* root = buildHuffmanTree(data, freqArr, size);
    
    char codes[256][MAX_TREE_HT];
    int arr[MAX_TREE_HT], top = 0;
    for(int i=0; i<256; i++) codes[i][0] = '\0';

    storeCodes(root, arr, top, codes);

    FILE *out = fopen(outputFile, "wb");
    if (!out) {
        printf("\n [!] Blad: Nie mozna utworzyc pliku wyjsciowego.\n");
        return;
    }

    fprintf(out, "TOTAL_CHARS: %ld\n", totalChars);
    
    printf("\n ----------------------------------------\n");
    printf(" Generowanie slownika i kodow:\n");
    for (int i = 0; i < size; i++) {
        fprintf(out, "%c: %d - %s\n", data[i], freqArr[i], codes[(unsigned char)data[i]]);
        printf(" '%c' : waga %d -> kod: %s\n", data[i], freqArr[i], codes[(unsigned char)data[i]]);
    }
    printf(" ----------------------------------------\n");
    
    fprintf(out, "---\n");

    in = fopen(inputFile, "rb");
    
    unsigned char buffer = 0;
    int bitCount = 0;

    while ((ch_int = fgetc(in)) != EOF) {
        char *code = codes[(unsigned char)ch_int];
        for (int i = 0; code[i] != '\0'; i++) {
            buffer = buffer << 1;
            if (code[i] == '1') {
                buffer = buffer | 1;
            }
            bitCount++;
            
            if (bitCount == 8) {
                fputc(buffer, out);
                buffer = 0;
                bitCount = 0;
            }
        }
    }
    
    if (bitCount > 0) {
        buffer = buffer << (8 - bitCount);
        fputc(buffer, out);
    }

    fclose(in);
    fclose(out);
    printf(" [OK] Sukces! Wynik zapisano w: %s\n", outputFile);
    printf(" (Plik wynikowy bedzie zawieral dziwne znaki po slowniku - to normalne!)\n");
}

void huffmanDecompression(char* inputFile, char* outputFile) {
    FILE *in = fopen(inputFile, "rb");
    if (!in) {
        printf("\n [!] Blad: Nie mozna otworzyc pliku: %s\n", inputFile);
        return;
    }
    
    long totalChars = 0;
    if (fscanf(in, "TOTAL_CHARS: %ld", &totalChars) != 1) {
         printf("\n [!] Blad formatu pliku (brak naglowka TOTAL_CHARS).\n");
         fclose(in);
         return;
    }
    fgetc(in);

    char mapChars[256];
    char mapCodes[256][MAX_TREE_HT];
    int mapSize = 0;
    char line[256];

    printf("\n [1/2] Wczytywanie slownika...\n");
    while(fgets(line, sizeof(line), in)) {
        if(strcmp(line, "---\n") == 0 || strcmp(line, "---\r\n") == 0) break;

        char c = line[0];
        char *token = strstr(line, " - ");
        if(token) {
            strcpy(mapCodes[mapSize], token + 3);
            mapCodes[mapSize][strcspn(mapCodes[mapSize], "\r\n")] = 0;
            mapChars[mapSize] = c;
            mapSize++;
        }
    }
    
    FILE *out = fopen(outputFile, "w");
    if (!out) {
        printf("\n [!] Blad: Nie mozna utworzyc pliku: %s\n", outputFile);
        fclose(in);
        return;
    }

    printf(" [2/2] Dekodowanie bitowe...\n");
    
    int ch_int;
    char currentCode[MAX_TREE_HT] = "";
    long decodedCount = 0;

    while((ch_int = fgetc(in)) != EOF && decodedCount < totalChars) {
        unsigned char byte = (unsigned char)ch_int;
        
        for (int i = 7; i >= 0; i--) {
            int bit = (byte >> i) & 1;
            
            int len = strlen(currentCode);
            if (bit == 1) strcat(currentCode, "1");
            else strcat(currentCode, "0");

            for(int j = 0; j < mapSize; j++) {
                if(strcmp(currentCode, mapCodes[j]) == 0) {
                    fputc(mapChars[j], out);
                    decodedCount++;
                    currentCode[0] = '\0';
                    
                    if(decodedCount == totalChars) goto end_decoding;
                    break;
                }
            }
        }
    }

end_decoding:
    fclose(in);
    fclose(out);
    printf("\n [OK] Sukces! Odtworzony plik: %s\n", outputFile);
}

int main() {
    struct MinHeap* minHeap = createMinHeap(100);
    int choice;
    char dataChar;
    unsigned freq;
    char inputFilename[100];
    char outputFilename[100];

    while(1) {
        system("cls"); 
        
        printf("\n============================================\n");
        printf("         PROJEKT: KODOWANIE HUFFMANA        \n");
        printf("============================================\n");
        printf("  [ KOLEJKA PRIORYTETOWA ]\n");
        printf("    1. Dodaj element\n");
        printf("    2. Pobierz element o najmniejszym priorytecie\n");
        printf("    3. Zmien priorytet (zmniejsz)\n");
        printf("    4. Zbuduj i wyswietl przykladowa kolejke\n");
        printf("\n  [ KODOWANIE HUFFMANA ]\n");
        printf("    5. KOMPRESJA PLIKU (BITOWA)\n");
        printf("    6. DEKOMPRESJA PLIKU (BITOWA)\n");
        printf("============================================\n");
        printf("    0. Wyjscie z programu\n");
        printf("============================================\n");
        printf(" Twoj wybor > ");
        
        if (scanf("%d", &choice) != 1) {
            while(getchar() != '\n'); 
            choice = -1;
        }

        printf("\n");

        switch(choice) {
            case 1:
                printf(" Podaj znak (pojedynczy): ");
                scanf(" %c", &dataChar);
                printf(" Podaj czestosc (liczba calkowita): ");
                scanf("%u", &freq);
                insertMinHeap(minHeap, newNode(dataChar, freq));
                printf(" -> Dodano element '%c' z priorytetem %u\n", dataChar, freq);
                break;
            case 2:
                if (minHeap->size > 0) {
                    struct MinHeapNode* minNode = extractMin(minHeap);
                    printf(" -> POBRANO MINIMUM: Znak '%c' (Priorytet: %d)\n", minNode->data, minNode->freq);
                } else {
                    printf(" [!] Kolejka jest pusta!\n");
                }
                break;
            case 3:
                printf(" Podaj znak do zmiany: ");
                scanf(" %c", &dataChar);
                printf(" Podaj NOWA, mniejsza czestosc: ");
                scanf("%u", &freq);
                decreaseKey(minHeap, dataChar, freq);
                printf(" -> Operacja zakonczona (jesli znak istnial).\n");
                break;
            case 4:
                minHeap->size = 0;
                char arr[] = { 'a', 'b', 'c', 'd', 'e', 'f' };
                unsigned freqArr[] = { 5, 9, 12, 13, 16, 45 };
                int size = sizeof(arr) / sizeof(arr[0]);
                for (int i = 0; i < size; ++i)
                    minHeap->array[i] = newNode(arr[i], freqArr[i]);
                minHeap->size = size;
                buildMinHeap(minHeap);
                printf(" -> Zbudowano przykladowa kolejke.\n");
                printHeap(minHeap);
                break;
            case 5:
                printf(" Nazwa pliku z tekstem (np. wejscie.txt): ");
                scanf("%s", inputFilename);
                printf(" Nazwa pliku wynikowego (np. wynik.txt): ");
                scanf("%s", outputFilename);
                huffmanCompression(inputFilename, outputFilename);
                break;
            case 6:
                printf(" Nazwa pliku skompresowanego (np. wynik.txt): ");
                scanf("%s", inputFilename);
                printf(" Nazwa pliku do zapisu (np. odtworzony.txt): ");
                scanf("%s", outputFilename);
                huffmanDecompression(inputFilename, outputFilename);
                break;
            case 0:
                printf(" Zamykanie programu...\n");
                return 0;
            default:
                printf(" [!] Niepoprawny wybor. Sprobuj ponownie.\n");
        }
        
        printf("\n (Wcisnij dowolny klawisz, aby wrocic do menu...)");
        system("pause >nul"); 
    }
    return 0;
}