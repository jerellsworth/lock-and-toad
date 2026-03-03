#include "bh.h"

void SearchResult_del(SearchResult *sr) {
    free(sr->steps);
    free(sr);
}

SearchNodeList *SearchNodeList_init(void) {
    return st_calloc(1, sizeof(SearchNodeList));
}

void SearchNodeList_del(SearchNodeList *nl) {
    if (nl->first) {
        SearchNode *n = nl->first;
        while (TRUE) {
            if (n == nl->last) {
                free(n);
                break;
            }
            SearchNode *prev = n;
            n = prev->_next;
            free(prev);
        }
    }
    free(nl);
}

void SearchNodeList_push(SearchNodeList *nl, SearchNode *n) {
    if (!(nl->first)) {
        nl->first = n;
        nl->last = n;
        return;
    }
    nl->last->_next = n;
    n->_prev = nl->last;
    nl->last = n;
}

SearchNode *SearchNodeList_pop_least_f(SearchNodeList *nl) {
    if (!(nl->first)) return NULL;
    SearchNode *best = NULL;
    if (nl->first == nl->last) {
        best = nl->first;
        nl->first = NULL;
        nl->last = NULL;
        return best;
    }
    u16 f_min = 0xFFFF;
    SearchNode *n = nl->first;
    while (TRUE) {
        if (n->f <= f_min) {
            f_min = n->f;
            best = n;
        }
        if (n == nl->last) break;
        n = n->_next;
    }
    if (best == nl->first) nl->first = best->_next;
    if (best == nl->last) nl->last = best->_prev;
    best->_prev->_next = best->_next;
    best->_next->_prev = best->_prev;
    best->_prev = NULL;
    best->_next = NULL;
    return best;
}

bool SearchNodeList_is_lower_f(SearchNodeList *nl, SearchNode *n) {
    if (!(nl->first)) return FALSE;
    SearchNode *visiting = nl->first;
    while (TRUE) {
        if (visiting->row == n->row
            && visiting->col == n->col
            && visiting->f <= n->f
        ) {
            return TRUE;
        }
        if (visiting == nl->last) break;
        visiting = visiting->_next;
    }
    return FALSE;
}

bool SearchNodeList_is_empty(SearchNodeList *nl) {
    return !(nl->first);
}

// grid is a 2d array where 0 is floor and 1 is wall
SearchResult *search(
    u8 (*grid)[BOARD_WIDTH],
    u8 grid_width,
    u8 grid_height,
    u8 start_x,
    u8 start_y,
    u8 target_x,
    u8 target_y
    ) {

    //u16 mem_free = MEM_getFree();

    // ref https://www.geeksforgeeks.org/dsa/a-search-algorithm/
    SearchNode *succ;
    SearchNode *q = NULL;
    SearchNode *solution = NULL;
    SearchNodeList *open = SearchNodeList_init();
    SearchNodeList *closed = SearchNodeList_init();
    SearchNodeList *successors = SearchNodeList_init();
    SearchNode *start = st_calloc(1, sizeof(SearchNode));
    start->col = start_x;
    start->row = start_y;
    SearchNodeList_push(open, start);
    u16 iterations = 0;
    bool terminated_early = FALSE;
    while (!SearchNodeList_is_empty(open)) {
        q = SearchNodeList_pop_least_f(open);
        if (iterations >= SEARCH_MAX_ITERATIONS) {
            solution = q;
            q = NULL;
            terminated_early = TRUE;
            break;
        }
        ++iterations;

        if (q->row > 0) {
            succ = st_calloc(1, sizeof(SearchNode));
            succ->row = q->row - 1;
            succ->col = q->col;
            SearchNodeList_push(successors, succ);
        }
        if (q->col > 0) {
            succ = st_calloc(1, sizeof(SearchNode));
            succ->row = q->row;
            succ->col = q->col - 1;
            SearchNodeList_push(successors, succ);
        }
        if (q->col < grid_width - 1) {
            succ = st_calloc(1, sizeof(SearchNode));
            succ->row = q->row;
            succ->col = q->col + 1;
            SearchNodeList_push(successors, succ);
        }
        if (q->row < grid_height - 1) {
            succ = st_calloc(1, sizeof(SearchNode));
            succ->row = q->row + 1;
            succ->col = q->col;
            SearchNodeList_push(successors, succ);
        }
        while (!SearchNodeList_is_empty(successors)) {
            succ = SearchNodeList_pop_least_f(successors);
            if (grid[succ->row][succ->col] > 0) {
                // this is a wall
                free(succ);
                continue;
            }
            succ->parent = q;
            if (succ->row == target_y && succ->col == target_x) {
                solution = succ;
                goto cleanup;
            }
            succ->g = q->g + 1;
            succ->h = abs(succ->row - target_y) + abs(succ->col - target_x);
            succ->f = succ->g + succ->h;

            if (SearchNodeList_is_lower_f(open, succ)) {
                free(succ);
                continue;
            }
            if (SearchNodeList_is_lower_f(closed, succ)) {
                free(succ);
                continue;
            }
            SearchNodeList_push(open, succ);
        }
        SearchNodeList_push(closed, q);
        q = NULL;
    }
    cleanup:
    SearchResult *sr = NULL;
    if (solution) {

        u16 len = 1;
        SearchNode *n = solution;
        while (n->parent) {
            ++len;
            n = n->parent;
        }
        Direction *steps = st_calloc(len - 1, sizeof(Direction));
        n = solution;
        u16 steps_idx = len - 2;
        while (n->parent) {
            s16 dx = n->parent->col - n->col;
            s16 dy = n->parent->row - n->row;
            if (dy < 0) {
                steps[steps_idx] = SOUTH;
            } else if (dx > 0) {
                steps[steps_idx] = WEST;
            } else if (dy > 0) {
                steps[steps_idx] = NORTH;
            } else {
                steps[steps_idx] = EAST;
            }
            --steps_idx;
            n = n->parent;
        }
        sr = st_calloc(1, sizeof(SearchResult));
        sr->steps = steps;
        sr->n_steps = len - 1;
        sr->terminated_early = terminated_early;

        free(solution);
    }
    if (q) free(q);
    SearchNodeList_del(open);
    SearchNodeList_del(closed);
    SearchNodeList_del(successors);

    /*
    if (sr) SearchResult_del(sr); 
    sr = NULL;
    s16 mem_lost = mem_free - MEM_getFree();
    char buf[41];
    sprintf(buf, "%05d", mem_lost);
    VDP_drawTextBG(BG_A, buf, 0, 0);
    */

    return sr; 
}
