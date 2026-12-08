# bayan

Консольная утилита для поиска дубликатов файлов.

## Установка

### Linux

```bash
# Из релиза
sudo dpkg -i bayan-*.deb

# Или из исходников
sudo apt-get install -y cmake build-essential libboost-all-dev
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
sudo cp build/bayan /usr/local/bin/


Windows
Скачай bayan.exe со страницы Releases и положи в любую папку (например C:\Tools\). Добавь папку в PATH, либо запускай по полному пути.

