#include<stdio.h>
#include<string.h>
#include<time.h>
#include<stdlib.h>

//handle the empty string case later
void newline_trimmer(char* str){
  size_t newline_index = strlen(str);
  if(str[newline_index - 1] == '\n'){
    str[newline_index - 1] = '\0';
  }
}

int getWordCount(const char* str){
  int isSpace = 1;
  int wordCount = 0;
  for(int i=0; i < strlen(str); i++){
    if(str[i] == ' '){
      isSpace = 1;
    }
    else if(str[i] != ' ' && isSpace == 1){
      ++wordCount;
      isSpace = 0;
    }
  }
  return wordCount;
}

void freeWords(char* words[]){
  int index = 0;
  while(words[index] != NULL){
    free(words[index]);
    words[index] = NULL;
    index++;
  }
}

//working but lot(s) of redundancy still
void getWords(const char* str, char* words[]){
  char word[50];  //Taken arbitralily 
  int word_len =  getWordCount(str);
  int inWord = 0;
  int word_index = 0;
  int words_index = 0;
  size_t str_len = strlen(str);
  for(int i=0; i<str_len; i++){
    if(str[i] != ' '){
      inWord = 1;
      word[word_index] = str[i];
      word_index++;

      if(i+1 == str_len){
        word[word_index] = '\0';
        words[words_index] = strdup((const char*)word);
        words_index++;
      }
    }
    
    else if(str[i] == ' ' && inWord == 1){
      word[word_index] = '\0';
      word_index = 0;
      inWord = 0;
      words[words_index] = strdup((const char*)word);
      words_index++;
    }
  }
  words[words_index] = NULL;
}

/*
//Word by word checking
float getAccuracy(char* usr_txt, char* txt){
  int wordCount = getWordCount(txt);
  char* usr_txt_words[20]; 
  char* txt_word[20];
  int mismatches = 0;
  float accuracy = 0.0f;
  getWords(usr_txt, usr_txt_words);
  getWords(txt, txt_word);
  for(int i=0; i<wordCount; i++){
    if(strcmp(usr_txt_words[i], txt_word[i]) != 0){
      ++mismatches;
    } 
  }
  freeWords(usr_txt_words);
  freeWords(txt_word);
  accuracy = (wordCount - mismatches) / (float)wordCount;
  return accuracy;
}
*/

//new
//Word by word checking
float getAccuracy(char* usr_txt, char* txt){
  int wordCount_txt = getWordCount(txt);
  int wordCount_usr_txt = getWordCount(usr_txt);
  int wordCountLargest = 0;
  int wordCountSmallest = 0;
  if(wordCount_txt>=wordCount_usr_txt){
    wordCountLargest = wordCount_txt;
    wordCountSmallest = wordCount_usr_txt;
  }
  else{
    wordCountLargest = wordCount_usr_txt;
    wordCountSmallest = wordCount_txt;
  }
  char* usr_txt_words[20]; 
  char* txt_word[20];
  int mismatches = 0;
  float accuracy = 0.0f;
  getWords(usr_txt, usr_txt_words);
  getWords(txt, txt_word);
  for(int i=0; i<wordCountSmallest; i++){
    if(strcmp(usr_txt_words[i], txt_word[i]) != 0){
      ++mismatches;
    } 
  }
  freeWords(usr_txt_words);
  freeWords(txt_word);
  accuracy = (wordCountLargest - (mismatches + (wordCountLargest-wordCountSmallest))) / (float)wordCountLargest;
  return accuracy;
}


/*
int getWords(const char* str){
  int isSpace = 1;
  int wordCount = 0;
  char word[50];  //figure out a better way for this later (fgets handles the very large user input tho)
  char* words[25] = {0};  //This as well
  int word_index = 0;
  for(int i=0; i < strlen(str); i++){
    if(str[i] == ' '){
      isSpace = 1;
    }
    else if(str[i] != ' ' && isSpace == 1){
      ++wordCount;
      isSpace = 0;
    }

    if(str[i] != ' ' && isSpace == 0){
      word[word_index] = str[i];
      ++word_index;
    }
  }
  return wordCount;
}
*/

int main(){
  char* txt = "The quick brown fox jumps over the lazy dog";
  struct timespec start, end;
  printf("Type: %s\n", txt);
  char usr_txt[256]; 
  clock_gettime(CLOCK_MONOTONIC, &start);
  fgets(usr_txt, sizeof(usr_txt), stdin);  
  clock_gettime(CLOCK_MONOTONIC, &end);

  double elapsed_time = (double)(end.tv_sec - start.tv_sec) + (double)((end.tv_nsec - start.tv_nsec) * 1e-9); 

  printf("Seconds: %d\n", end.tv_sec - start.tv_sec);
  printf("Nano Seconds: %d\n", end.tv_nsec - start.tv_nsec);
  printf("Total: %.4f\n", elapsed_time);

  newline_trimmer(usr_txt);
  float accuracy = getAccuracy(usr_txt, txt) * 100;
  float wpm = getWordCount(usr_txt)/(elapsed_time/60);
  printf("Words per minute: %.2f\n", wpm);
  printf("Accuracy: %.2f\n", accuracy);
  return 0;
}



