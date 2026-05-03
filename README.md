# Численное решение двумерного уравнения Пуассона методом конечных разностей

Данный проект реализует решение двумерного уравнения Пуассона методом конечных разностей с использованием библиотеки INMOST (итерационный решатель BiCGStab + предобуславливатель ILU2).

## Установка библиотеки INMOST

Для начала необходимо скачать исходный код библиотеки (https://github.com/INMOST-DEV/INMOST):

```bash
git clone https://github.com/INMOST-DEV/INMOST.git
```

Затем скомпилировать и установить её в локальную папку:

```bash
mkdir INMOST-build
mkdir INMOST-install
cd INMOST-build/
cmake -DUSE_AUTODIFF=OFF -DUSE_MPI=OFF -DCMAKE_INSTALL_PREFIX=../INMOST-install ../INMOST
make all
make install
cd ..
```

## Запуск
``` ./build.sh ```

``` ./run.sh   ```

``` python3 src/Graphic.py ```