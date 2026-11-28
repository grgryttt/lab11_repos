/* заголовний файл -- функції введення даних з контролем помилок користувача */

#ifndef INPUT_H
#define INPUT_H

/* вводить ціле число з діапазону [min; max], повторює запит при помилці */
int ReadInt(const char* prompt, const int min, const int max);

/* вводить непорожнє ім'я файлу у буфер name розміром size байтів */
void ReadFileName(const char* prompt, char* name, const int size);

#endif
