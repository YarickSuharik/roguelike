# Курсовой проект: Roguelike-игра

Консольная ролевая игра (RPG) в жанре Roguelike, пошаговая механика, случайные враги, сундуки и лут. Проект реализован на двух языках: C++ и C#.

## Сборка

Готовый exe должен лежать рядом с папкой `RL_Data`.

### C++ (проект RL_C++)

Требуется Windows x64, Visual Studio 2022 Build Tools с рабочей нагрузкой **Desktop development with C++** и Windows 10/11 SDK. Сборщик — MSVC `cl`.

#### 1. Автоматическая сборка

Из корня проекта:

```
build-cpp.cmd
```

Скрипт сам находит Visual Studio через `vswhere.exe`, вызывает `VsDevCmd.bat` для x64 и собирает самодостаточный `roguelike-cpp.exe` в корне. Используется статическая CRT (`/MT`), поэтому VC Redistributable для запуска не нужен.

Запуск из корня:

```
roguelike-cpp.exe
```

#### 2. Ручная сборка

Подготовить окружение MSVC:

```
call "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\Common7\Tools\VsDevCmd.bat" -arch=x64 -host_arch=x64 -no_logo
```

Перейти в папку C++:

```
cd /d "C:\путь\к\проекту\RL_C++"
```

Собрать exe:

```
cl /nologo /EHsc /std:c++20 /MT /O2 /utf-8 *.cpp /Fe:"..\roguelike-cpp.exe"
```

Ключевые параметры `cl`: `/std:c++20` — стандарт C++20, `/MT` — статическая CRT, `/O2` — оптимизация, `/Fe` — имя и путь итогового exe.

### C# (проект RL_C#)

Требуется Windows x64 и .NET SDK 8. Сборщик — `dotnet` CLI / MSBuild. Сам exe после публикации самодостаточный (self-contained single-file), .NET на компьютере для запуска не нужен.

#### 1. Автоматическая сборка

Из корня проекта:

```
build-csharp.cmd
```

Скрипт сам находит `dotnet`, проверяет наличие SDK 8 и публикует `roguelike-csharp.exe` в корень. При первой публикации может понадобиться интернет для загрузки runtime-pack.

Запуск из корня:

```
roguelike-csharp.exe
```

#### 2. Ручная сборка

Перейти в папку C#:

```
cd RL_C#
```

Опубликовать exe:

```
dotnet publish RL_CSharp.csproj -c Release -r win-x64 --self-contained true -p:PublishSingleFile=true -p:IncludeNativeLibrariesForSelfExtract=true -p:EnableCompressionInSingleFile=true -p:AssemblyName=roguelike-csharp -p:DebugType=None -p:DebugSymbols=false -o ..
```

Параметры публикации: `-c Release` — конфигурация Release; `-r win-x64` — Windows x64; `--self-contained true` — включить .NET runtime в exe; `PublishSingleFile` — один файл; `AssemblyName` — имя `roguelike-csharp`; `-o ..` — положить результат в корень проекта.

## О проекте

* **Процедурная генерация:** каждый запуск игры создаёт лабиринт с комнатами, коридорами, врагами и лутом.
* **Пошаговый игровой процесс:** окружение и монстры двигаются только после действия игрока.
* **Перманентная смерть (Permadeath):** после смерти персонажа прогресс забега теряется, предметы в рейде уничтожаются, общее хранилище сохраняется.
