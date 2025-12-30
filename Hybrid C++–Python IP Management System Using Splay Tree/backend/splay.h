#ifndef SPLAY_H
#define SPLAY_H

#ifdef __cplusplus
extern "C" {
#endif

void insert_ip(int ip);
int search_ip(int ip);
void inorder(char* buffer, int bufferSize);

#ifdef __cplusplus
}
#endif

#endif
