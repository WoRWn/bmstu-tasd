import random

def generate_numbers_file():
    filename = input("Введите имя файла: ").strip()
    if not filename:
        print("Имя файла не может быть пустым!")
        return
    
    try:
        count = int(input("Введите количество чисел для добавления в файл: "))
        if count <= 0:
            print("Количество чисел должно быть положительным!")
            return
    except ValueError:
        print("Некорректный ввод количества чисел!")
        return
    
    try:
        numbers = list(range(1, count * 5 + 1))
        random.shuffle(numbers)
        
        with open(filename, 'w') as file:
            for i in range(count):
                file.write(f"{numbers[i]} ")
        
        print(f"Успешно сгенерирован файл '{filename}' с {count} уникальными числами от 1 до {count}")
        
    except IOError as e:
        print(f"Ошибка при записи в файл: {e}")

if __name__ == "__main__":
    generate_numbers_file()