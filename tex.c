
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <stdio.h>
#include <ctype.h>
#include <errno.h>

/*Defines*/
#define CTRL_KEY(k) ((k) & 0x1f)

/*DataTypes*/

struct termios orig_termios; //To get the attributes before the program

/*Terminal Related*/

void enableRawMode(); // Program always in cannonical mode would be undesirable
void disableRawMode(); //We need to reset the terminal to original when we reset from the program
void die(const char *c); //Error Handling



/*Init*/
int main() {
  enableRawMode();
  while (1) {
    char c = '\0';
    if (read(STDIN_FILENO,&c,1) == -1 && errno != EAGAIN) die("read");
    if (iscntrl(c)){
      printf("%d\r\n", c);
    } else {
      printf("%d ('%c')\r\n", c, c);
    }
    if (c == CTRL_KEY('q')) break;
  }
  return 0;
}

void die(const char *c) {
  perror(c);
  exit(1);
}

void disableRawMode() {
  if(tcsetattr(STDIN_FILENO,TCSAFLUSH,&orig_termios) == -1) die("tcsetattr");

}


void enableRawMode() {
  if(tcgetattr(STDIN_FILENO,&orig_termios) == -1) die("tcsetattr"); //tcgetattr -> gets terminal flags
  atexit(disableRawMode);
  struct termios raw = orig_termios;

  raw.c_iflag &= ~(IXON | BRKINT | INPCK | ISTRIP |
                   ICRNL); // IXON - control characters IEXTEN - Ctrl+V // ICRNL - carriage and newline
  raw.c_cflag |= (CS8);    //Tradition to follow :) 
  raw.c_oflag &= ~(OPOST); //OPOST - Output post processing
  raw.c_lflag &= ~(ECHO | IEXTEN | ICANON | ISIG); // ECHO - to stop printing
                                                   //  ICANON - cannonical mode off ISIG - For special combinations
  raw.c_cc[VMIN] = 0;
  raw.c_cc[VTIME] = 1;
  if(tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw) == -1) die("tcsetattr"); //tcsetattr -> set flags
}
