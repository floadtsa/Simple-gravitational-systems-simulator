## Simple gravitational systems simulator (SGSS)

SGSS було створено в межах шкільного проєкту з фізики в навчальних цілях.

Для коректної компіляції необхідно додати влісні файли `glad.h`, `glad.o` та `glm.h` у відповідні папки всередині каталогу `include`.
Після цього виконайте:

``` bash
cd build
./make
```
Використання:

Ви можете змінити конфігурацію системи у файлі `main.cpp`, дотримуючись наведених там простих інструкцій. Щоб змінити основні параметри моделювання, зверніться до файлу `global.h`.
- 1, 2, 3, 4, 5 для перемикання графіків.
- Пробіл для зупинки часу моделювання.

----

The SGSS was created as a part school physics project for educational purposes.

For correct compilation, you need to add own files `glad.h`, `glad.o`, and `glm.h` to the appropriate folders within the `include` directory.
Then:

``` bash
cd build
./make
```
Usage:

You can modify the system configuration in the `main.cpp` file by following the simple tutorial in it. To change the most significant simulation parameters, refer to the `global.h` file. 
- 1, 2, 3, 4,5 for switching graphs.
- Space for stopping simulation time


