#ifndef SEARCH_H
#define SEARCH_H

#define U8_ARRAY_START_SIZE 16

#include "bh.h"

#define SEARCH_MAX_ITERATIONS 8

struct SearchResult_s {
    u16 n_steps;
    Direction *steps;
    bool terminated_early;
};

void SearchResult_del(SearchResult *sr);

typedef struct SearchNode_s SearchNode;

struct SearchNode_s {
    SearchNode *parent;
    u16 f;
    u16 g;
    u16 h;
    u8 row;
    u8 col;

    SearchNode *_next;
    SearchNode *_prev;
};

typedef struct {
    SearchNode *first;
    SearchNode *last;
} SearchNodeList;

SearchNodeList *SearchNodeList_init(void);
void SearchNodeList_del(SearchNodeList *nl);
void SearchNodeList_push(SearchNodeList *nl, SearchNode *n);
SearchNode *SearchNodeList_pop_least_f(SearchNodeList *nl);
bool SearchNodeList_is_lower_f(SearchNodeList *nl, SearchNode *n);
bool SearchNodeList_is_empty(SearchNodeList *nl);

// grid is a 2d array where 0 is floor and 1 is wall
SearchResult *search(
    u8 (*grid)[BOARD_WIDTH],
    u8 grid_width,
    u8 grid_height,
    u8 start_x,
    u8 start_y,
    u8 target_x,
    u8 target_y
    );

#endif
