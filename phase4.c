#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/time.h>

const char* ONES[] = {"", "One", "Two", "Three", "Four", "Five", "Six", "Seven", "Eight", "Nine"};
const char* TEENS[] = {"Ten", "Eleven", "Twelve", "Thirteen", "Fourteen", "Fifteen", 
                       "Sixteen", "Seventeen", "Eighteen", "Nineteen"};
const char* TENS[] = {"", "", "Twenty", "Thirty", "Forty", "Fifty", "Sixty", "Seventy", "Eighty", "Ninety"};

void twoDigitNumber(int n, char* result) {
    result[0] = '\0';
    if (n == 0) return;
    if (n < 10) strcpy(result, ONES[n]);
    else if (n < 20) strcpy(result, TEENS[n - 10]);
    else {
        int tenPart = n / 10;
        int onePart = n % 10;
        if (onePart == 0) strcpy(result, TENS[tenPart]);
        else sprintf(result, "%s %s", TENS[tenPart], ONES[onePart]);
    }
}

void threeDigitNumber(int n, char* result) {
    result[0] = '\0';
    if (n < 100) { twoDigitNumber(n, result); return; }
    char temp[50] = "";
    twoDigitNumber(n % 100, temp);
    if (strlen(temp) > 0) sprintf(result, "%s Hundred %s", ONES[n / 100], temp);
    else sprintf(result, "%s Hundred", ONES[n / 100]);
}

void numberToEnglish(long long n, char* result) {
    result[0] = '\0';
    if (n == 0) { strcpy(result, "Zero"); return; }
    char third[100] = "", second[100] = "", first[100] = "", billionPart[100] = "";
    threeDigitNumber(n % 1000, third); n /= 1000;
    threeDigitNumber(n % 1000, second); n /= 1000;
    threeDigitNumber(n % 1000, first); n /= 1000;
    threeDigitNumber(n % 1000, billionPart);

    char current[500] = "";
    if (strlen(billionPart) > 0) sprintf(current + strlen(current), "%s Billion ", billionPart);
    if (strlen(first) > 0) sprintf(current + strlen(current), "%s Million ", first);
    if (strlen(second) > 0) sprintf(current + strlen(current), "%s Thousand ", second);
    if (strlen(third) > 0) sprintf(current + strlen(current), "%s", third);

    int len = strlen(current);
    if (len > 0 && current[len - 1] == ' ') current[len - 1] = '\0';
    strcpy(result, current);
}

int main() {
    struct timeval program_start, program_end;
    gettimeofday(&program_start, NULL);

    // Seed the random number generator
    srand(time(NULL));

    // Open in text write mode
    FILE *file = fopen("output.txt", "w");
    if (file == NULL) {
        printf("Error opening file!\n");
        return 1;
    }

    // Allocate a large buffer for strings to reduce context switching
    // 1 million strings * ~150 chars max = ~150MB
    char *text_buffer = (char *)malloc(150000000);
    if (text_buffer == NULL) {
        printf("Memory allocation failed!\n");
        fclose(file);
        return 1;
    }

    printf("Generating English numbers up to 10 batches. Press Ctrl+C to stop...\n");

    int count = 0;
    while (count < 10) {
        struct timeval loop_start, loop_end;
        gettimeofday(&loop_start, NULL);

        size_t buffer_pos = 0;
        for (int i = 0; i < 1000000; i++) {
            // Generate number between 1 and 1,000,000,000
            // rand() on macOS returns up to 2^31-1, so modulo 1B is uniformly distributed enough for our use-case
            long long num = (long long)rand() % 1000000000LL + 1;
            
            char word[500];
            numberToEnglish(num, word);
            
            // Append to our text_buffer manually
            buffer_pos += sprintf(text_buffer + buffer_pos, "%s\n", word);
        }

        // Write the entire text buffer in one go
        fwrite(text_buffer, 1, buffer_pos, file);
        fflush(file); // Flush to ensure it gets written out before crash/interrupt

        gettimeofday(&loop_end, NULL);
        long elapsed_usec = (loop_end.tv_sec - loop_start.tv_sec) * 1000000L + 
                            (loop_end.tv_usec - loop_start.tv_usec);
        
        printf("Loop %d execution time: %f seconds\n", count, elapsed_usec / 1000000.0);
        count++;
    }
    
    // The code below is unreachable now, but kept for completeness
    free(text_buffer);
    fclose(file);

    gettimeofday(&program_end, NULL);
    double time_spent = (program_end.tv_sec - program_start.tv_sec) + 
                        (program_end.tv_usec - program_start.tv_usec) / 1000000.0;
    printf("Execution time: %f seconds\n", time_spent);

    return 0;
}
