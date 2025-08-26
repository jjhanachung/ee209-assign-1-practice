/*
 * tokenizer209.c
 * Author: <YOUR NAME>
 * Student ID: <YOUR ID>
 *
 * A DFA-based tokenizer that reads from stdin and writes three counts
 * to stdout: "<words> <sentences> <characters>\n".
 *
 * Definitions:
 * - Word: one or more alphanumeric chars (isalnum).
 * - Sentence: one or more words ending when we first encounter '.', '?', or
 *   '!' after at least one word since the previous sentence end.
 * - Character: any byte read from stdin (ASCII per spec).
 *
 * I/O:
 * - Input:  standard input stream
 * - Output: standard output stream
 * - Return: EXIT_SUCCESS on normal completion
 *
 * Globals: none
 */

#include <stdio.h>
#include <ctype.h>
#include <assert.h>
#include <stdlib.h>
#include <stdbool.h>

enum DFAState { STATE_OW, STATE_IW, STATE_ES };

static inline bool is_sent_punct(int c) {
  return (c == '.') || (c == '?') || (c == '!');
}

int main(void)
{
  int c;
  unsigned long n_words = 0;
  unsigned long n_sents = 0;
  unsigned long n_chars = 0;

  /* number of words seen since the last sentence boundary */
  unsigned int cur_sent_words = 0;

  enum DFAState state = STATE_OW;

  while ((c = getchar()) != EOF) {
    n_chars++;

    switch (state) {
      case STATE_IW:
        if (isalnum(c)) {
          /* stay in word */
        } else if (is_sent_punct(c)) {
          /* close sentence only once on first punctuation */
          n_sents++;
          cur_sent_words = 0;
          state = STATE_ES;
        } else {
          /* whitespace (per spec) ends the word */
          state = STATE_OW;
        }
        break;

      case STATE_OW:
        if (isalnum(c)) {
          /* entering a new word */
          n_words++;
          cur_sent_words++;
          state = STATE_IW;
        } else if (is_sent_punct(c)) {
          /* enter E_S only if there has been at least one word
             in the current sentence; otherwise remain OUT of word */
          if (cur_sent_words > 0) {
            n_sents++;
            cur_sent_words = 0;
            state = STATE_ES;
          } else {
            /* ignore stray punctuation before any word */
            /* remain in STATE_OW */
          }
        } else {
          /* whitespace: stay OUT of word */
        }
        break;

      case STATE_ES:
        if (isspace(c) || is_sent_punct(c)) {
          /* remain in end-of-sentence "sink" through
             trailing spaces and punctuation */
          /* state unchanged */
        } else if (isalnum(c)) {
          /* start next sentence's first word */
          n_words++;
          cur_sent_words = 1;
          state = STATE_IW;
        } else {
          /* per spec, inputs are alnum/space/sent-punct; if any other,
             treat as OUT of word conservatively */
          state = STATE_OW;
        }
        break;

      default:
        /* should be unreachable */
        assert(0);
    }
  }

  /* print exactly: "<words> <sentences> <characters>\n" */
  printf("%lu %lu %lu\n", n_words, n_sents, n_chars);
  return EXIT_SUCCESS;
}
