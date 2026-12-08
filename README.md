# Сістэмнае праграмаванне — Win32 API (Практычная і самастойная работы)

*[Беларуская](#беларуская) | [English](#english)*

---

## Беларуская

Рэпазіторый змяшчае рашэнне Visual Studio з вучэбнымі праектамі па курсе **«Сістэмнае праграмаванне»** на мове **C++** з выкарыстаннем **Win32 API** (варыянт 8).

### Апісанне праектаў

* **`SP_Pr1-2/` (Практычная работа № 1–2)**
  Дэсктопнае WinAPI-прыкладанне з графічным інтэрфейсам і апрацоўкай падзей:
  * стварэнне даччыных элементаў кіравання (`Edit`, `ListBox`, `Button`);
  * счытванне тэксту з поля ўводу ў буфер памяці з фіксацыяй бягучага сістэмнага часу (`GetLocalTime`);
  * даданне радкоў у спіс (`LB_ADDSTRING`) і вывад тэксту па кліку левай кнопкі мышы (`WM_LBUTTONDOWN`);
  * поўны жыццёвы цыкл акна (`WM_CREATE`, `WM_COMMAND`, `WM_PAINT`, `WM_DESTROY`).

* **`Project1/` (`SamostRabota1-2_var8` — Самастойная работа, варыянт 8)**
  Базавае Win32 GUI-прыкладанне з беларускамоўным інтэрфейсам:
  * рэгістрацыя ўласнага класа акна (`WNDCLASSEX`) і запуск цыкла апрацоўкі паведамленняў;
  * вывад тэксту ў кліенцкую вобласць праз GDI (`BeginPaint` / `TextOut`);
  * апрацоўка завяршэння працы праграмы (`WM_DESTROY`).

* **`SP_1-2_var8/`** — базавы шаблон Win32-праекта Visual Studio.

### Тэхналогіі і патрабаванні
* **Мова:** C++
* **API:** Windows API (Win32, GDI)
* **Асяроддзе распрацоўкі:** Microsoft Visual Studio 2022 (v17.13+)
* **Платформы зборкі:** `x64`, `x86` (`Debug` / `Release`)

### Зборка і запуск
1. Клануйце рэпазіторый або спампуйце архіў з праектам.
2. Адкрыйце файл рашэння (`.sln`) у **Visual Studio 2022**.
3. У **Solution Explorer** націсніце правай кнопкай мышы на патрэбны праект (`SP_Pr1-2` або `SamostRabota1-2_var8`) і абярыце **Set as Startup Project**.
4. Націсніце `Ctrl + F5` для кампіляцыі і запуску.

---

## English

This repository contains a Microsoft Visual Studio solution with **C++** projects for the **System Programming** course using the **Win32 API** (Variant 8).

### Projects Overview

* **`SP_Pr1-2/` (Practical Work #1–2)**
  A desktop Win32 API application featuring GUI controls and event handling:
  * creation of child controls (`Edit`, `ListBox`, `Button`);
  * reading text from an input field into a memory buffer along with the current system time (`GetLocalTime`);
  * adding items to a list box (`LB_ADDSTRING`) and rendering text on left mouse button clicks (`WM_LBUTTONDOWN`);
  * handling core window lifecycle messages (`WM_CREATE`, `WM_COMMAND`, `WM_PAINT`, `WM_DESTROY`).

* **`Project1/` (`SamostRabota1-2_var8` — Independent Work, Variant 8)**
  A foundational Win32 GUI application with a Belarusian-language interface:
  * registering a custom window class (`WNDCLASSEX`) and running the message loop;
  * rendering text in the client area using Windows GDI (`BeginPaint` / `TextOut`);
  * handling application termination (`WM_DESTROY`).

* **`SP_1-2_var8/`** — Default Visual Studio Win32 project template.

### Tech Stack & Requirements
* **Language:** C++
* **API:** Windows API (Win32, GDI)
* **IDE:** Microsoft Visual Studio 2022 (v17.13+)
* **Build Platforms:** `x64`, `x86` (`Debug` / `Release`)

### Build & Run
1. Clone the repository or download the source archive.
2. Open the `.sln` solution file in **Visual Studio 2022**.
3. In **Solution Explorer**, right-click the desired project (`SP_Pr1-2` or `SamostRabota1-2_var8`) and select **Set as Startup Project**.
4. Press `Ctrl + F5` to build and run.
