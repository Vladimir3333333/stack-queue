#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif
#include <iostream>
#include <limits>
#include <stdexcept>
#include <utility>
#include "tqueue.h"
#include "tsort.h"
#include "tstack.h"

using namespace std;

#ifdef _WIN32

class ConsoleUtf8Guard
{
  UINT oldOutputCP;
  UINT oldInputCP;
public:
  ConsoleUtf8Guard()
    : oldOutputCP(GetConsoleOutputCP()), oldInputCP(GetConsoleCP())
  {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
  }

  ~ConsoleUtf8Guard()
  {
    if (oldOutputCP != 0)
      SetConsoleOutputCP(oldOutputCP);
    if (oldInputCP != 0)
      SetConsoleCP(oldInputCP);
  }

  ConsoleUtf8Guard(const ConsoleUtf8Guard&) = delete;
  ConsoleUtf8Guard& operator=(const ConsoleUtf8Guard&) = delete;
};
#endif

void ignoreLine()
{
  cin.clear();
  cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

bool readInt(int& value)
{
  if (cin >> value)
    return true;

  if (!cin.eof())
  {
    ignoreLine();
    cout << "Ошибка: ожидалось целое число." << endl;
  }
  return false;
}

void printStack(TStack<int> stack)
{
  if (stack.empty())
  {
    cout << "Стек пуст." << endl;
    return;
  }

  cout << "Стек (сверху вниз):";
  while (!stack.empty())
    cout << ' ' << stack.pop();
  cout << endl;
}

void printQueue(TQueue<int> queue)
{
  if (queue.empty())
  {
    cout << "Очередь пуста." << endl;
    return;
  }

  cout << "Очередь (от начала к концу):";
  while (!queue.empty())
    cout << ' ' << queue.dequeue();
  cout << endl;
}

void printMenu()
{
  cout << "\nДоступные штуки\n"
    << "  1 - показать стек\n"
    << "  2 - положить число в стек\n"
    << "  3 - извлечь число из стека\n"
    << "  4 - отсортировать стек двумя стеками\n"
    << "  5 - показать очередь\n"
    << "  6 - поставить число в очередь\n"
    << "  7 - извлечь число из очереди\n"
    << "  8 - очистить стек и очередь\n"
    << "  0 - выход\n";
}

int main()
{
#ifdef _WIN32
  ConsoleUtf8Guard encoding;
#endif

  TStack<int> stack;
  TQueue<int> queue(5);

  cout << "Демонстрация стека, циклической очереди и сортировки двумя стеками."
    << "\nЁмкость очереди: 5 элементов. Ёмкость стека растёт автоматически."
    << endl;

  while (true)
  {
    printMenu();
    cout << "Выберите действие: ";

    int choice = -1;
    if (!readInt(choice))
    {
      if (cin.eof())
      {
        cout << "\nВвод завершён." << endl;
        break;
      }
      continue;
    }

    if (choice == 0)
    {
      cout << "Завершение работы." << endl;
      break;
    }

    try
    {
      switch (choice)
      {
      case 1:
        printStack(stack);
        break;
      case 2:
      {
        int value = 0;
        cout << "Введите целое число для стека: ";
        if (!readInt(value))
        {
          if (cin.eof())
            return 0;
          break;
        }
        stack.push(value);
        cout << "Число " << value << " добавлено на вершину. Размер стека: "
          << stack.size() << '.' << endl;
        break;
      }
      case 3:
        cout << "Извлечено из стека: " << stack.pop() << endl;
        break;
      case 4:
        if (stack.empty())
          cout << "Стек пуст, сортировать нечего." << endl;
        else
        {
          stack = sortStack(std::move(stack));
          cout << "Готово: минимум на вершине, при извлечении числа идут по возрастанию."
            << endl;
          printStack(stack);
        }
        break;
      case 5:
        printQueue(queue);
        cout << "Занято " << queue.size() << " из " << queue.capacity() << " мест." << endl;
        break;
      case 6:
      {
        int value = 0;
        cout << "Введите целое число для очереди: ";
        if (!readInt(value))
        {
          if (cin.eof())
            return 0;
          break;
        }
        queue.enqueue(value);
        cout << "Число " << value << " поставлено в конец очереди. Размер очереди: "
          << queue.size() << '.' << endl;
        break;
      }
      case 7:
        cout << "Извлечено из очереди: " << queue.dequeue() << endl;
        break;
      case 8:
        stack.clear();
        queue.clear();
        cout << "Стек и очередь очищены." << endl;
        break;
      default:
        cout << "Нет такого пункта меню." << endl;
        break;
      }
    }
    catch (const exception& error)
    {
      cout << "Ошибка: " << error.what() << endl;
    }
  }

  return 0;
}
