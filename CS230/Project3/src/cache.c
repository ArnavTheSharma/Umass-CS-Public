#include "cache.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "cpu.h"
#include "lru.h"

char *make_block(int block_size) {
  // TODO:
  //   Make and initialize a block of memory given the block_size.
  //   Note that the memory should be initialized with zeros.

  return (char *) calloc(block_size, 1);
}

Line *make_lines(int line_count, int block_size) {
  // TODO:
  //   Make and initialize the lines given the line count.
  //   Then make and initialize the blocks using make_block function.
  //
  
  Line *lines = (Line *) malloc(line_count * sizeof(Line));
  for (int i = 0; i < line_count; i++) {
    lines[i].valid = 0;
    lines[i].tag = 0;
    lines[i].block = make_block(block_size);
    lines[i].block_size = block_size;
  }
  return lines;

}

Set *make_sets(int set_count, int line_count, int block_size) {
  // TODO:
  //   Make and initialize the sets given the set count. Then
  //   make and initialize the lines and blocks.
  //
  
  Set *sets = (Set *) malloc(set_count * sizeof(Set));
  for (int i = 0; i < set_count; i++) {
    sets[i].line_count = line_count;
    sets[i].lru_queue = NULL;
    sets[i].lines = make_lines(line_count, block_size);
  }
  return sets;

}

Cache *make_cache(int set_bits, int line_count, int block_bits) {
  Cache *cache = NULL;
  // TODO:
  //   Make and initialize the cache, sets, lines, and blocks.
  //   You should use the `exp2` function to determine the
  //   set_count and block_count from the set_bits and block_bits
  //   respectively (use `man exp2` from the command line).
  //
  // ADD YOUR CODE HERE:

  cache = (Cache *)malloc(sizeof(Cache));

  int set_count = (int)exp2(set_bits);
  int block_size = (int)exp2(block_bits);

  cache->set_bits = set_bits;
  cache->block_bits = block_bits;
  cache->set_count = set_count;
  cache->block_size = block_size;
  cache->line_count = line_count;
  cache->sets = make_sets(set_count, line_count, block_size);

  // END TODO

  // Create LRU queues for sets:
  if (cache != NULL) {
    lru_init(cache);
  }

  return cache;
}

void delete_block(char *accessed) { free(accessed); }

void delete_lines(Line *lines, int line_count) {
  for (int i = 0; i < line_count; i++) {
    delete_block(lines[i].block);
  }
  free(lines);
}

void delete_sets(Set *sets, int set_count) {
  for (int i = 0; i < set_count; i++) {
    delete_lines(sets[i].lines, sets[i].line_count);
  }
  free(sets);
}

void delete_cache(Cache *cache) {
  lru_destroy(cache);
  delete_sets(cache->sets, cache->set_count);
  free(cache);
}

SearchInfo get_bits(Cache *cache, address_type address) {
  SearchInfo result;

  // TODO:
  //  Extract the set bits, tag bits, and block bits from a 32-bit address into
  //    result.
  //

  unsigned int block_mask = (1 << cache->block_bits) - 1;
  unsigned int set_mask = (1 << cache->set_bits) - 1;

  result.offset = address & block_mask;
  result.set_id = (address >> cache->block_bits) & set_mask;
  result.tag = address >> (cache->block_bits + cache->set_bits);

  return result;
}

AccessResult cache_access(Cache *cache, TraceLine *trace_line) {
  SearchInfo bits = get_bits(cache, trace_line->address);
  unsigned int s = bits.set_id;
  unsigned int t = bits.tag;
  unsigned int b = bits.offset;

  // Get the set:
  Set *set = &cache->sets[s];

  // Get the line:
  LRUResult result;
  lru_fetch(set, t, &result);
  Line *line = result.line;

  // If it was a miss we will clear the accessed bits:
  if (result.access != HIT) {
    for (int i = 0; i < cache->block_size; i++) {
      line->block[i] = 0;
    }
  }

  // Then set the accessed byte to 1:
  line->block[b] = 1;

  return result.access;
}
