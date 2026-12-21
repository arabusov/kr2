#ifndef IO_H
#define IO_H

extern char curr_str[];
extern int lineno, col, prev_line_col;
extern char fname[];
/* iface for scan.c */
extern int gch(void);
extern void ungch(int);

#endif /* IO_H */
