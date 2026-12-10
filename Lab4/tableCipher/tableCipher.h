/** @file
 * @author Урусов В. Э.
 * @version 1.0
 * @date 10.12.2026
 * @copyright ПГУ
 * @brief Заголовочный файл модуля шифрования методом табличной маршрутной перестановки
 */
#pragma once
#include <string>
#include <stdexcept>

/** @brief Класс-исключение модуля шифрования
 * @details Производный от std::invalid_argument. Позволяет отличить
 * ошибки, возбужденные модулем шифрования, от ошибок стандартной библиотеки.
 */
class cipher_error : public std::invalid_argument {
public:
    /** @brief Конструктор из строки std::string
     * @param [in] what_arg Текст сообщения об ошибке
     */
    explicit cipher_error(const std::string& what_arg)
    : std::invalid_argument(what_arg) {}
    /** @brief Конструктор из C-строки
     * @param [in] what_arg Текст сообщения об ошибке
     */
    explicit cipher_error(const char* what_arg)
    : std::invalid_argument(what_arg) {}
};

/** @brief Шифрование методом табличной маршрутной перестановки
 * @details Ключом является количество столбцов таблицы (длина строки-ключа).
 * Маршрут записи: по горизонтали слева направо, сверху вниз.
 * Маршрут считывания: сверху вниз, справа налево.
 * Неполная последняя строка таблицы дополняется символом 'X'.
 * Ключ устанавливается в конструкторе.
 * @warning Реализация только для английского алфавита
 */
class tableCipher
{
private:
    std::string key;   ///< ключ: длина строки задает число столбцов таблицы

    /** @brief Валидация ключа
     * @param [in] s Ключ
     * @return Ключ, приведенный к верхнему регистру
     * @throw cipher_error, если ключ пустой, короче двух символов или содержит не-буквы
     */
    std::string  getValidKey(const std::string& s);

    /** @brief Валидация открытого текста
     * @param [in] s Открытый текст
     * @return Текст в верхнем регистре без не-букв
     * @throw cipher_error, если после удаления не-букв текст пустой
     */
    std::string  getValidOpenText(const std::string& s);

    /** @brief Валидация зашифрованного текста
     * @param [in] s Зашифрованный текст
     * @return Тот же текст без изменений
     * @throw cipher_error, если текст пустой или содержит символы, отличные от прописных букв
     */
    std::string  getValidCipherText(const std::string& s);

public:
    /// Конструктор без параметров запрещен, чтобы нельзя было создать шифратор без ключа
    tableCipher() = delete;

    /** @brief Конструктор для установки ключа
     * @param [in] skey Ключ. Длина строки равна числу столбцов таблицы (не менее 2).
     * Строчные буквы автоматически преобразуются к прописным.
     * @throw cipher_error, если ключ пустой, короче двух символов или содержит не-буквы
     */
    explicit tableCipher(const std::string& skey);

    /** @brief Зашифровывание
     * @param [in] open_text Открытый текст. Не должен быть пустой строкой.
     * Строчные символы автоматически преобразуются к прописным.
     * Все не-буквы удаляются. Неполная последняя строка таблицы дополняется символом 'X'.
     * @return Зашифрованная строка
     * @throw cipher_error, если текст пустой
     */
    std::string encrypt(const std::string& open_text);

    /** @brief Расшифровывание
     * @param [in] cipher_text Зашифрованный текст. Состоит только из прописных букв,
     * его длина должна быть кратна числу столбцов.
     * @return Расшифрованная строка. Символы-заполнители 'X' в конце не удаляются.
     * @throw cipher_error, если текст пустой, содержит недопустимые символы
     * или его длина не кратна числу столбцов
     */
    std::string decrypt(const std::string& cipher_text);
};
