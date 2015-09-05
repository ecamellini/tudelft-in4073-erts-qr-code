// RX FIFO
#define FIFOSIZE 30
char	fifo[FIFOSIZE];
int		iptr, optr;

// define the functions
void uart_init(void);
void isr_rs232_rx(void);
void isr_rs232_tx(void);
void uart_delete_char(void);
