#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>

//初始化：
//申请一块大内存，再切分成32块小内存，用链表串起来
//小内存前8个字节存地址，后24个字节存数据
//申请一块大内存的时候在申请一块空间存储可用数量
//
//申请内存：
//先看可用数量是否大于零，不大于则返回空（失败）
//如果大于零，先取出当前头节点的地址，记为 返回指针
//读取 返回指针 所在内存的前 8 个字节里的内容，把这个内容作为新的头节点
//把可用数量减一
//把 返回指针 交给用户
//
//释放内存：
//把可用数量加一
//释放过来的内存指向的地址复制头节点地址，让其变为头节点
//指针移向释放过来的内存

#define BLOCK_SIZE 32

typedef struct Block{
    struct Block* next;
    char data[BLOCK_SIZE - sizeof(struct Block*)];
}Block;
typedef struct{
    Block* head;
    size_t free_count;
}MemoryPool;


// 函数
MemoryPool* init(){
    Block* pool = malloc(32*sizeof(Block));
    if (!pool) 
        return NULL;

    MemoryPool* mp = malloc(sizeof(MemoryPool));
    if (!mp) {
        free(pool);
        return NULL;
    }

    for(int i=0; i<31; i++){
        pool[i].next = &pool[i+1];
    }
    pool[31].next = NULL;

    mp->head = &pool[0];
    mp->free_count = 32;

    return mp;
}

void* my_malloc(MemoryPool* mp){
    if(mp->free_count == 0){
        return NULL;
    }

    Block* ptr = mp->head;
    mp->head = ptr->next;
    mp->free_count--;

    return (void*)ptr->data;
}

void my_free(MemoryPool* mp, void* ptr){
    if (ptr == NULL) return;

    Block* block = (Block*)((char*)ptr - offsetof(Block, data));
    block->next = mp->head;
    mp->head = block;
    mp->free_count++;
}

// 测试函数
int main() {
    MemoryPool* mp = init();
    printf("初始化完成，空闲块数: %zu\n", mp->free_count);

    void* p1 = my_malloc(mp);
    void* p2 = my_malloc(mp);
    printf("分配 p1 = %p, p2 = %p\n", p1, p2);
    printf("剩余块数: %zu\n", mp->free_count);

    my_free(mp, p1);
    printf("释放 p1 后，剩余块数: %zu\n", mp->free_count);

    void* p3 = my_malloc(mp);
    printf("重新分配 p3 = %p (应该和 p1 相同)\n", p3);

    return 0;
}