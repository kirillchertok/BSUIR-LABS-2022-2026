def caesar_cipher(text, key, mode='encrypt'):
    result = ""
    for char in text:
        if char.isalpha():
            shift = key if mode == 'encrypt' else -key
            if char.isupper():
                result += chr((ord(char) + shift - 65) % 26 + 65)
            else:
                result += chr((ord(char) + shift - 97) % 26 + 97)
        else:
            result += char
    return result

def vigenere_cipher(text, key, mode='encrypt'):
    result = ""
    key_length = len(key)
    key_as_int = [ord(k.upper()) - 65 for k in key]
    key_index = 0

    for char in text:
        if char.isalpha():
            shift = key_as_int[key_index % key_length]
            if mode == 'decrypt':
                shift = -shift

            if char.isupper():
                result += chr((ord(char) - 65 + shift) % 26 + 65)
            else:
                result += chr((ord(char) - 97 + shift) % 26 + 97)

            key_index += 1
        else:
            result += char
    return result

def main():
    with open('input.txt', 'r') as file:
        text = file.read()

    action = input("Выберите действие (encrypt/decrypt): ").strip().lower()
    if action not in ['encrypt', 'decrypt']:
        print("Неверное действие!")
        return

    algorithm = input("Выберите алгоритм (caesar/vigenere): ").strip().lower()
    if algorithm not in ['caesar', 'vigenere']:
        print("Неверный алгоритм!")
        return

    if algorithm == 'caesar':
        try:
            key = int(input("Введите ключ (число): "))
        except ValueError:
            print("Ключ должен быть числом!")
            return
    else:
        key = input("Введите ключ (строка): ").upper()
        if not key.isalpha():
            print("Ключ должен состоять только из букв!")
            return

    if algorithm == 'caesar':
        result = caesar_cipher(text, key, action)
    else:
        result = vigenere_cipher(text, key, action)

    print(f"Результат: {result}")

    with open('output.txt', 'w') as file:
        file.write(result)

if __name__ == "__main__":
    main()