#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define BUFFER_SIZE 2048

char *zero(char*);
char *gnl(void);
int main(void);

char *zero(char *p) {
    unsigned int n; // counter

    for (n = 0; n < BUFFER_SIZE; *(p + n++));

    return p;
}

char *gnl(){
    unsigned int n; // n is the counter
    char *p, *s; // s is the start of the buffer
    int returnVal;

    s = p = malloc(BUFFER_SIZE);
    n = 0;
    zero(s);
     
    // 0 = return
    // -1 = return (unless its the first byte)
    // \n = return above
    // \r\n above
    // otherwise(char etc.) = aff to buffer and continue

    while (1) {
        returnVal = read(0, p, 1);
        if (returnVal < 1) 
        {
            if (n < 1)
                return 0;
            else
                return s;
        }
        else if (n > (BUFFER_SIZE - 2))
            return s;

        switch(*p) {
            case 0:
            case '\n':
                *p = 0;
                return s;
                break;
            case '\r':
                *p = 0;
                break;
            default:
                p++;
                n++;
        }
    }

    return (n < 1) ? 0 : s;

}

int main(){
    char *p1, *p2;

    p1 = gnl();
    p2 = gnl();

    printf(
        "'%s'\n"
        "'%s'\n",
        p1, p2
    );

    free(p2);
    free(p1);

    return 0;
}