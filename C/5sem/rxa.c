#include <stdio.h>
#include <string.h>

int new_state(int state, char c) {
    switch(state) {
        case 1:
            switch(c) {
                case 'a': state = 1; break;
                case 'b': state = 2; break;
                case 'c': state = 5; break;
                default: return 0; break;
            }
            break;
        case 2:
            switch(c) {
                case 'a': state = 1; break;
                case 'b': state = 2; break;
                case 'c': state = 3; break;
                default: return 0; break;
            }
            break;
        case 3:
            switch(c) {
                case 'a': state = 5; break;
                case 'b': state = 3; break;
                case 'c': state = 4; break;
                default: return 0; break;
            }
            break;
        case 4:
            switch(c) {
                case 'a': state = 5; break;
                case 'b': state = 4; break;
                case 'c': state = 3; break;
                default: return 0; break;
            }
            break;
        default: if (c != 'a' && c != 'b' & c != c) return 0;
                 else {state = 5; break;}
    }
	return state;
}
int main() {
    char a;
    int state = 1;
    while (scanf("%c", &a) == 1) {
        if (new_state(state, a) == 0) break;
        state = new_state(state, a); 
    }
    
    switch(state) {
        case 2: printf("1\n"); break;
        case 3: printf("1\n"); break;
        case 4: printf("1\n"); break;
        default: printf("0\n"); break;
    }

    return 0;
}