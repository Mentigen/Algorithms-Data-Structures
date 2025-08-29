// #include <iostream>
// #include <cctype>
// #include <cstring>

// // Структура для хранения счетчиков элементов
// struct CountNode {
//     long long counts[26]; // Счетчики для элементов 'A' до 'Z'
//     CountNode* next;      // Указатель на следующий узел в стеке
// };

// // Функция для инициализации нового узла CountNode
// void initializeCountNode(CountNode* node) {
//     for(int i = 0; i < 26; ++i) {
//         node->counts[i] = 0;
//     }
//     node->next = nullptr;
// }

// // Функция для добавления нового узла в стек (при открытии скобки)
// void pushStack(CountNode** top) {
//     CountNode* newNode = new CountNode;
//     initializeCountNode(newNode);
//     newNode->next = *top;
//     *top = newNode;
// }

// // Функция для удаления верхнего узла стека, умножения его счетчиков на множитель и добавления к предыдущему узлу
// void popStack(CountNode** top, long long multiplier) {
//     if(*top == nullptr || (*top)->next == nullptr) {
//         // Стек пуст или остался только базовый узел, ничего не делаем
//         return;
//     }
//     CountNode* temp = *top;
//     *top = (*top)->next;
//     // Умножаем счетчики текущего узла на множитель и добавляем к новому верхнему узлу
//     for(int i = 0; i < 26; ++i) {
//         if(temp->counts[i] > 0) {
//             (*top)->counts[i] += temp->counts[i] * multiplier;
//         }
//     }
//     delete temp; // Освобождаем память удалённого узла
// }

// // Функция для добавления количества элемента в текущий уровень стека
// void addElement(CountNode* top, int index, long long count) {
//     if(top != nullptr) {
//         top->counts[index] += count;
//     }
// }

// // Функция для чтения числа из строки, начиная с индекса i
// long long read_number(const char *input, int &i, int len) {
//     if (i >= len || !isdigit(input[i])) { // Если текущий символ не цифра
//         return 1; // Возвращаем 1 по умолчанию
//     }
//     long long num = 0;
//     while (i < len && isdigit(input[i])) { // Читаем все цифры подряд
//         num = num * 10 + (input[i] - '0');
//         i++;
//     }
//     return num; // Возвращаем считанное число
// }

// int main() {
//     // Выделяем динамическую память для ввода
//     // Максимальная длина строки по условию задачи - 10^7 символов
//     // Добавляем 1 для завершающего нуля
//     char *input = new char[10000010];

//     // Считываем строку с помощью std::cin
//     std::cin >> input;
//     int len = strlen(input); // Находим длину строки

//     // Инициализируем стек базовым узлом
//     CountNode* stack = new CountNode;
//     initializeCountNode(stack);

//     int i = 0; // Индекс для перебора строки
//     while(i < len) {
//         if(input[i] == '(') { // Если встретилась открывающая скобка
//             pushStack(&stack); // Добавляем новый уровень в стек
//             i++;
//         }
//         else if(input[i] == ')') { // Если встретилась закрывающая скобка
//             i++;
//             // Читаем множитель после скобки, если есть
//             long long multiplier = read_number(input, i, len);
//             // Удаляем верхний уровень стека и умножаем его счетчики на множитель
//             popStack(&stack, multiplier);
//         }
//         else if(isupper(input[i])) { // Если встретилась заглавная буква (элемент)
//             int elem = input[i] - 'A'; // Определяем индекс элемента (0 для 'A', 1 для 'B' и т.д.)
//             i++;
//             // Читаем число после элемента, если есть
//             long long num = read_number(input, i, len);
//             // Добавляем количество элемента в текущий уровень стека
//             addElement(stack, elem, num);
//         }
//         else {
//             // Согласно условию задачи, формула всегда корректна
//             // Поэтому другие символы не должны встречаться
//             // Если всё же встретились, просто пропускаем
//             i++;
//         }
//     }

//     // После обработки всей строки, получаем финальные счетчики
//     long long finalCounts[26];
//     for(int j = 0; j < 26; ++j) {
//         finalCounts[j] = stack->counts[j];
//     }

//     // Освобождаем память базового узла стека
//     delete stack;

//     // Выводим результат в алфавитном порядке
//     for(int j = 0; j < 26; j++) {
//         if(finalCounts[j] > 0) { // Если элемент присутствует
//             std::cout << static_cast<char>('A' + j); // Выводим букву элемента
//             if(finalCounts[j] > 1) { // Если количество больше 1
//                 std::cout << finalCounts[j]; // Выводим количество
//             }
//         }
//     }
//     std::cout << "\n"; // Переход на новую строку

//     // Освобождаем память, выделенную под ввод
//     delete[] input;

//     return 0;
// }
