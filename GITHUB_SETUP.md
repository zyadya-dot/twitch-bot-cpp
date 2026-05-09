# Настройка GitHub для Автоматической Сборки Windows EXE

## 📋 Что Это Даст

После настройки GitHub + AppVeyor:
- ✅ Автоматическая сборка Windows EXE при каждом `git push`
- ✅ Готовый EXE доступен для скачивания в течение 10-15 минут
- ✅ Полностью портативный EXE без зависимостей
- ✅ Бесплатно для публичных репозиториев

---

## 🚀 Пошаговая Инструкция

### Шаг 1: Создайте GitHub Репозиторий

1. Перейдите на https://github.com/new
2. Заполните:
   - **Repository name**: `twitch-bot-cpp`
   - **Description**: `Twitch Bot Control Center - C++ Edition with Qt6`
   - **Public** (выберите публичный репозиторий)
3. Нажмите **Create repository**

### Шаг 2: Загрузите Код на GitHub

```bash
cd /home/ubuntu/twitch-bot-cpp

# Добавьте удалённый репозиторий
git remote add origin https://github.com/YOUR_USERNAME/twitch-bot-cpp.git

# Переименуйте ветку на main (если нужно)
git branch -M main

# Загрузите код
git push -u origin main
```

**Замените `YOUR_USERNAME` на ваше имя пользователя GitHub!**

### Шаг 3: Настройте AppVeyor (Вариант A - Рекомендуется)

AppVeyor - это облачный CI/CD сервис, специализирующийся на Windows сборках.

1. Перейдите на https://ci.appveyor.com
2. Нажмите **Sign up** и авторизуйтесь через GitHub
3. Нажмите **New project**
4. Выберите ваш репозиторий `twitch-bot-cpp`
5. AppVeyor автоматически найдёт `appveyor.yml` и начнёт сборку!

**Готово!** 🎉 AppVeyor будет собирать Windows EXE при каждом push.

### Шаг 4: Настройте GitHub Actions (Вариант B - Альтернатива)

GitHub Actions встроен в GitHub и работает автоматически.

1. Перейдите в ваш репозиторий
2. Нажмите **Actions** (в верхнем меню)
3. GitHub автоматически найдёт `.github/workflows/build-windows.yml`
4. Нажмите **Enable**

**Готово!** GitHub Actions будет собирать Windows EXE автоматически.

---

## 📥 Как Скачать Готовый EXE

### Через AppVeyor:

1. Перейдите на https://ci.appveyor.com/project/YOUR_USERNAME/twitch-bot-cpp
2. Откройте последний успешный build
3. Нажмите **Artifacts**
4. Скачайте `twitch-bot-cpp.exe`

### Через GitHub Actions:

1. Перейдите в ваш репозиторий на GitHub
2. Нажмите **Actions**
3. Откройте последний успешный workflow run
4. Нажмите **Artifacts**
5. Скачайте `twitch-bot-cpp-windows`

---

## 🔄 Как Запустить Новую Сборку

Просто сделайте любое изменение и push:

```bash
# Например, отредактируйте README.md
echo "# Updated" >> README.md

# Загрузьте изменение
git add README.md
git commit -m "Update README"
git push origin main
```

AppVeyor и GitHub Actions автоматически начнут сборку!

---

## ⚙️ Что Происходит При Сборке

1. **Запускается Windows VM** на облачном сервере
2. **Устанавливаются зависимости**: Qt6, MSVC, vcpkg
3. **Компилируется код** в Release режиме
4. **Создаётся EXE** с статически слинкованными библиотеками
5. **Загружается в Artifacts** для скачивания

Весь процесс занимает **10-15 минут**.

---

## 📊 Статус Сборки

Вы можете добавить badge статуса в README.md:

### AppVeyor:
```markdown
[![Build status](https://ci.appveyor.com/api/projects/status/YOUR_PROJECT_ID?svg=true)](https://ci.appveyor.com/project/YOUR_USERNAME/twitch-bot-cpp)
```

### GitHub Actions:
```markdown
[![Build Windows EXE](https://github.com/YOUR_USERNAME/twitch-bot-cpp/workflows/Build%20Windows%20EXE/badge.svg)](https://github.com/YOUR_USERNAME/twitch-bot-cpp/actions)
```

---

## 🐛 Если Сборка Не Работает

### Проверьте логи:

**AppVeyor:**
1. Откройте проект на https://ci.appveyor.com
2. Нажмите на failed build
3. Посмотрите логи в разделе **Build**

**GitHub Actions:**
1. Перейдите в **Actions** в вашем репозитории
2. Откройте failed workflow
3. Посмотрите логи в разделе **Build**

### Частые ошибки:

| Ошибка | Решение |
|--------|--------|
| `Qt6 not found` | Проверьте версию Qt в `appveyor.yml` |
| `CMake not found` | Переустановите CMake в workflow |
| `Compiler error` | Проверьте синтаксис C++ кода |
| `Link error` | Убедитесь, что все библиотеки в `target_link_libraries` |

---

## 💡 Советы

1. **Используйте AppVeyor** - он специализируется на Windows сборках
2. **Проверяйте логи** - они содержат всю информацию об ошибках
3. **Коммитьте часто** - каждый commit запускает новую сборку
4. **Используйте теги** для релизов:
   ```bash
   git tag v1.0.0
   git push origin v1.0.0
   ```

---

## 📝 Итоговый Чек-лист

- [ ] Создан GitHub репозиторий
- [ ] Код загружен на GitHub (`git push`)
- [ ] AppVeyor подключен к репозиторию
- [ ] Первая сборка успешна
- [ ] EXE скачан и протестирован
- [ ] GitHub Actions настроен (опционально)

---

## 🎉 Готово!

Теперь у вас есть полностью автоматизированная система сборки Windows EXE!

Просто пушьте код, и через 10-15 минут готовый EXE будет доступен для скачивания.

**Вопросы?** Смотрите логи сборки или документацию AppVeyor/GitHub Actions.
