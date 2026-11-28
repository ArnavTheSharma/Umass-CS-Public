#include <data.h>
#include <stdio.h>
#include <stdlib.h>

int convertCharToNumber(char ch) {
  if (ch >= '0' && ch <= '9') {
    return ch - '0';
  } else if (ch >= 'A' && ch <= 'F') {
    return ch - 'A' + 10;
  } else {
    return -1;
  }
}

char convertNumberToChar(int n) {
  if (n >= 0 && n <= 9) {
    return n + '0';
  } else if (n >= 10 && n <= 15) {
    return n - 10 + 'A';
  } else {
    return 0;
  }
}

Data convert_to_base_n(Data src, unsigned char n) {
  Data new_data;

  DataNode *curr = src.data;
  unsigned int value = 0;
  for (int i = 0; i < src.len; i++) {
    if (curr == NULL) break;
    unsigned char currDigitVal = curr->number;

    value = (value * src.base) + convertCharToNumber(currDigitVal); 
    curr = curr->next;
  }

  new_data.data = NULL;
  new_data.len = 0;
  new_data.number_bits = src.number_bits;
  new_data.base = n;
  new_data.sign = src.sign;
  
  if (value == 0) {
    new_data.data = (DataNode*) malloc(sizeof(DataNode));
    new_data.data->number = convertNumberToChar(0);
    new_data.data->next = NULL;
    new_data.len = 1;
    return new_data;
  }

  while (value > 0) {
    int remainder = value % n;
    
    DataNode *newNode = (DataNode*) malloc(sizeof(DataNode));
    newNode->number = convertNumberToChar(remainder);
    
    newNode->next = new_data.data;
    new_data.data = newNode;
    
    new_data.len++;
    value /= n;
  }

  return new_data;
}

Data convert_int_to_data(int number, unsigned char base, unsigned char number_bits) {
  Data new_data;
  new_data.data = NULL;
  new_data.base = base;
  new_data.number_bits = number_bits;
  new_data.sign = 1;
  new_data.len = 0;

  unsigned long int mask;
  if (number_bits == 32) {
    mask = 0xFFFFFFFFFFFFFFFF; // gets you 11111...111 (32 bits)
  } else {
    mask = (1U << number_bits) - 1;
  }
  unsigned long int val = ((unsigned int)number) & (mask);

  if (val == 0) {
    DataNode* node = (DataNode*) malloc(sizeof(DataNode));
    node->number = convertNumberToChar(0);
    node->next = NULL;   
    new_data.data = node; 
    new_data.len = 1;
  } else {
    while (val > 0) {
      int remainder = val % base;
      
      DataNode *newNode = (DataNode*) malloc(sizeof(DataNode));
      newNode->number = convertNumberToChar(remainder);
      
      newNode->next = new_data.data;
      new_data.data = newNode;
      
      new_data.len++;
      val /= base;
    }
  }
  
  return new_data;
}

Data left_shift(Data src, int n) {
  Data new_data;

  DataNode *curr = src.data;
  unsigned int value = 0;
  // turn into number
  for (int i = 0; i < src.len; i++) {
    if (curr == NULL) break;
    unsigned char currDigitVal = curr->number;

    value = (value * src.base) + convertCharToNumber(currDigitVal); 
    curr = curr->next;
  }


  unsigned long shifted = value << n;

  new_data = convert_int_to_data((int) shifted, 2, src.number_bits);
  new_data.sign = src.sign;
  return new_data;
}

Data right_shift(Data src, int n) {
  Data new_data;

  DataNode *curr = src.data;
  unsigned int value = 0;
  // turn into number
  for (int i = 0; i < src.len; i++) {
    if (curr == NULL) break;
    unsigned char currDigitVal = curr->number;

    value = (value * src.base) + convertCharToNumber(currDigitVal); 
    curr = curr->next;
  }

  unsigned int shifted;
  if (src.sign == 1) {
    shifted = (unsigned int)((int)value >> n);
  } else {
    shifted = value >> n;
  }
  new_data = convert_int_to_data((int) shifted, 2, src.number_bits);
  new_data.sign = src.sign;
  return new_data;
}
