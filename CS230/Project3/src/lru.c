#include "lru.h"
#include <stdio.h>
#include <stdlib.h>
#include "cache.h"

void lru_init_queue(Set *set) {
  LRUNode *s = NULL;
  LRUNode **pp = &s;  // place to chain in the next node
  for (int i = 0; i < set->line_count; i++) {
    Line *line = &set->lines[i];
    LRUNode *node = (LRUNode *)(malloc(sizeof(LRUNode)));
    node->line = line;
    node->next = NULL;
    (*pp) = node;
    pp = &((*pp)->next);
  }
  set->lru_queue = s;
}

void lru_init(Cache *cache) {
  Set *sets = cache->sets;
  for (int i = 0; i < cache->set_count; i++) {
    lru_init_queue(&sets[i]);
  }
}

void lru_destroy(Cache *cache) {
  Set *sets = cache->sets;
  for (int i = 0; i < cache->set_count; i++) {
    LRUNode *p = sets[i].lru_queue;
    LRUNode *n = p;
    while (p != NULL) {
      p = p->next;
      free(n);
      n = p;
    }
    sets[i].lru_queue = NULL;
  }
}

void lru_fetch(Set *set, unsigned int tag, LRUResult *result) {
  // TODO:
  // Implement the LRU algorithm to determine which line in
  // the cache should be accessed.
  //

  LRUNode *node = set->lru_queue;
  LRUNode *prev = NULL;
  LRUNode *cold_candidate = NULL;
  LRUNode *cold_prev = NULL;
  LRUNode *tail = NULL;
  LRUNode *tail_prev = NULL;

  while (node != NULL) {
    // if it's a hit
    if (node->line->valid && node->line->tag == tag) {
      result->access = HIT;
      result->line = node->line;

      if (prev != NULL) {
        prev->next = node->next;
        node->next = set->lru_queue;
        set->lru_queue = node;
      }
      return;
    }

    // first invalid line for miss
    if (!node->line->valid && cold_candidate == NULL) {
      cold_candidate = node;
      cold_prev = prev;
    }

    tail_prev = prev;
    tail = node;
    prev = node;
    node = node->next;
  }

  if (cold_candidate != NULL) {
    // Cold miss
    cold_candidate->line->valid = 1;
    cold_candidate->line->tag = tag;
    result->access = COLD_MISS;
    result->line = cold_candidate->line;

    if (cold_prev != NULL) {
      cold_prev->next = cold_candidate->next;
      cold_candidate->next = set->lru_queue;
      set->lru_queue = cold_candidate;
    }
  } else {
    // Conflict miss
    tail->line->tag = tag;
    result->access = CONFLICT_MISS;
    result->line = tail->line;

    if (tail_prev != NULL) {
      tail_prev->next = NULL;
      tail->next = set->lru_queue;
      set->lru_queue = tail;
    }
  }

}
