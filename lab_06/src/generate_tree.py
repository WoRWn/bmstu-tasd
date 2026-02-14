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
        with open("out/" + filename, 'w') as file:
            for i in range(count):
                number = random.randint(0, 100)
                file.write(f"{number} ")
        
        print(f"Успешно сгенерирован файл '{filename}' с {count} случайными числами")
        
    except IOError as e:
        print(f"Ошибка при записи в файл: {e}")

if __name__ == "__main__":
    generate_numbers_file()