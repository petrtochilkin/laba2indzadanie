#include "pch.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::IO;

public ref class Animal abstract
{
public:
    virtual void MakeSound() abstract;
    virtual String^ GetTypeName() abstract;
};

// Собака
public ref class Dog : public Animal
{
public:
    virtual void MakeSound() override
    {
        Console::WriteLine(" Гав");
    }

    virtual String^ GetTypeName() override
    {
        return "Собака";
    }
};

// Кошка
public ref class Cat : public Animal
{
public:
    virtual void MakeSound() override
    {
        Console::WriteLine(" Мяу");
    }

    virtual String^ GetTypeName() override
    {
        return "Кошка";
    }
};

// Корова
public ref class Cow : public Animal
{
public:
    virtual void MakeSound() override
    {
        Console::WriteLine(" Му");
    }

    virtual String^ GetTypeName() override
    {
        return "Корова";
    }
};


void SaveAnimals(List<Animal^>^ animals, String^ filename)
{
    StreamWriter^ writer = gcnew StreamWriter(filename);
    for each(Animal ^ animal in animals)
    {
        writer->WriteLine(animal->GetTypeName());
    }
    writer->Close();
    Console::WriteLine("Сохранено в файл: {0}", filename);
}


List<Animal^>^ LoadAnimals(String^ filename)
{
    List<Animal^>^ animals = gcnew List<Animal^>();

    if (!File::Exists(filename))
    {
        Console::WriteLine("Файл не найден: {0}", filename);
        return animals;
    }

    StreamReader^ reader = gcnew StreamReader(filename);
    String^ line;

    while ((line = reader->ReadLine()) != nullptr)
    {
        if (line->Contains("Собака"))
            animals->Add(gcnew Dog());
        else if (line->Contains("Кошка"))
            animals->Add(gcnew Cat());
        else if (line->Contains("Корова"))
            animals->Add(gcnew Cow());
    }
    reader->Close();

    Console::WriteLine("Загружено из файла: {0} животных", animals->Count);
    return animals;
}

int main(array<System::String^>^ args)
{
    Console::WriteLine("=== Программа Животные и их звуки ===");

    
    List<Animal^>^ animals = gcnew List<Animal^>();

   
    animals->Add(gcnew Cat());
    animals->Add(gcnew Cat());
    animals->Add(gcnew Cow());
    animals->Add(gcnew Dog());
    animals->Add(gcnew Cat());
    animals->Add(gcnew Cat());
    animals->Add(gcnew Cow());
    animals->Add(gcnew Dog());
    animals->Add(gcnew Cow());

    // Выводим звуки каждого животного по порядку
    Console::WriteLine("\n--- Звуки животных по порядку ---");
    for (int i = 0; i < animals->Count; i++)
    {
        Console::Write("Животное {0}: ", i + 1);
        animals[i]->MakeSound();
    }

    // Подсчет животных по видам
    int dogCount = 0;
    int catCount = 0;
    int cowCount = 0;

    for each(Animal ^ animal in animals)
    {
        if (dynamic_cast<Dog^>(animal) != nullptr)
        {
            dogCount++;
        }
        else if (dynamic_cast<Cat^>(animal) != nullptr)
        {
            catCount++;
        }
        else if (dynamic_cast<Cow^>(animal) != nullptr)
        {
            cowCount++;
        }
    }

    Console::WriteLine("\n--- Количество животных по видам ---");
    Console::WriteLine("Собак: {0}", dogCount);
    Console::WriteLine("Кошек: {0}", catCount);
    Console::WriteLine("Коров: {0}", cowCount);
    Console::WriteLine("Всего животных: {0}", animals->Count);

    Console::WriteLine("\n--- сериализация ---");
    SaveAnimals(animals, "animals_simple.txt");

    Console::WriteLine("\n--- десериализация ---");
    List<Animal^>^ loadedAnimals = LoadAnimals("animals_simple.txt");

    if (loadedAnimals->Count > 0)
    {
        Console::WriteLine("Загруженные животные:");
        for (int i = 0; i < loadedAnimals->Count; i++)
        {
            Console::Write("Животное {0} ({1}): ", i + 1, loadedAnimals[i]->GetTypeName());
            loadedAnimals[i]->MakeSound();
        }
    }

    Console::ReadLine();
    return 0;
}