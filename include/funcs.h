#ifndef FUNCS_H
#define FUNCS_H

void ish_loop(void);
char *ish_read_line(void);
char **ish_parse_line(char *line);
int ish_launch(char **args);

#endif
