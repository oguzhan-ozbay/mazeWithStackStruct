# Derleyici ve bayraklar
CC = g++
CFLAGS = -Wall -std=c++11

# Hedef program
TARGET = bin/Labirent.exe

# Kaynak dosyalar
SOURCES = src/main.cpp src/Stack.cpp src/Labirent.cpp

# Varsayılan hedef
all: directories $(TARGET)
	@echo.
	@echo ==========================================
	@echo Derleme basarili!
	@echo ==========================================
	@echo Calistirmak icin: $(TARGET)
	@echo veya: mingw32-make run
	@echo ==========================================
	@echo.

# Klasörleri oluştur
directories:
	@if not exist "bin" mkdir bin
	@if not exist "src" mkdir src
	@if not exist "include" mkdir include

# Executable oluştur
$(TARGET): $(SOURCES)
	@echo Programi derleniyor...
	$(CC) $(CFLAGS) -I./include $(SOURCES) -o $@

# Temizlik
clean:
	@echo Temizlik yapiliyor...
	@if exist "bin\*.exe" del /Q bin\*.exe
	@echo Temizlik tamamlandi.

# Programı çalıştır
run: all
	@echo.
	@echo ==========================================
	@echo Program calistiriliyor...
	@echo ==========================================
	@echo.
	@$(TARGET)

.PHONY: all clean run directories