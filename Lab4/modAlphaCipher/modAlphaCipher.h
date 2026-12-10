/** @file
 * @author Урусов В. Э.
 * @version 1.0
 * @date 10.12.2026
 * @copyright ПГУ
 * @brief Заголовочный файл модуля шифрования методом Гронсфельда (русский алфавит)
 */
#pragma once
#include <vector>
#include <string>
#include <map>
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

/** @brief Шифрование методом Гронсфельда
 * @details Ключ устанавливается в конструкторе.
 * Для зашифровывания и расшифровывания предназначены методы encrypt и decrypt.
 * Символы сообщения складываются с символами ключа по модулю 33
 * (размер русского алфавита).
 * @warning Реализация только для русского алфавита (33 буквы, включая Ё)
 */
class modAlphaCipher
{
private:
    std::wstring numAlpha = L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ"; ///< алфавит по порядку
    std::map<wchar_t, int> alphaNum;                              ///< ассоциативный массив "номер по символу"
    std::vector<int> key;                                         ///< ключ в числовом виде

    /** @brief Преобразование "строка-вектор"
     * @param [in] s Строка из букв алфавита
     * @return Вектор номеров букв в алфавите
     */
    std::vector<int> convert(const std::wstring& s);

    /** @brief Преобразование "вектор-строка"
     * @param [in] v Вектор номеров букв в алфавите
     * @return Строка из букв алфавита
     */
    std::wstring     convert(const std::vector<int>& v);

    /** @brief Валидация ключа
     * @param [in] s Ключ
     * @return Ключ, приведенный к верхнему регистру
     * @throw cipher_error, если ключ пустой или содержит символы, не являющиеся буквами русского алфавита
     */
    std::wstring getValidKey(const std::wstring& s);

    /** @brief Валидация открытого текста
     * @param [in] s Открытый текст
     * @return Текст в верхнем регистре, из которого удалены все символы, не являющиеся буквами русского алфавита
     * @throw cipher_error, если после удаления лишних символов текст пустой
     */
    std::wstring getValidOpenText(const std::wstring& s);

    /** @brief Валидация зашифрованного текста
     * @param [in] s Зашифрованный текст
     * @return Тот же текст без изменений
     * @throw cipher_error, если текст пустой или содержит символы, отличные от прописных букв русского алфавита
     */
    std::wstring getValidCipherText(const std::wstring& s);

public:
    /// Конструктор без параметров запрещен, чтобы нельзя было создать шифратор без ключа
    modAlphaCipher() = delete;

    /** @brief Конструктор для установки ключа
     * @param [in] skey Ключ. Строчные буквы автоматически преобразуются к прописным.
     * @throw cipher_error, если ключ пустой, содержит недопустимые символы
     * или является вырожденным (более половины символов ключа равны букве "А")
     */
    explicit modAlphaCipher(const std::wstring& skey);

    /** @brief Зашифровывание
     * @param [in] open_text Открытый текст. Не должен быть пустой строкой.
     * Строчные символы автоматически преобразуются к прописным.
     * Все не-буквы удаляются.
     * @return Зашифрованная строка
     * @throw cipher_error, если текст пустой
     */
    std::wstring encrypt(const std::wstring& open_text);

    /** @brief Расшифровывание
     * @param [in] cipher_text Зашифрованный текст. Не должен быть пустой строкой
     * и должен состоять только из прописных букв русского алфавита.
     * @return Расшифрованная строка
     * @throw cipher_error, если текст пустой или содержит недопустимые символы
     */
    std::wstring decrypt(const std::wstring& cipher_text);
};
