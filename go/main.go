package main

import (
	"bufio"
	"fmt"
	"os"
	"sort"
	"strings"
)

func main() {
	data, err := os.ReadFile("regions.txt")
	codes := strings.Fields(string(data))
	if err != nil || len(codes) == 0 {
		fmt.Fprintln(os.Stderr, "Не удалось загрузить regions.txt")
		os.Exit(1)
	}
	regions := make(map[string]bool)
	for _, code := range codes {
		regions[code] = true
	}
	parking := make(map[string]string)
	names := map[string]string{"1": "Автомобиль", "2": "Мотоцикл", "3": "Прицеп"}
	in := bufio.NewScanner(os.Stdin)
	for {
		fmt.Println("1 Проверка | 2 Въезд | 3 Выезд | 4 На парковке | 0 Выход")
		if !in.Scan() || in.Text() == "0" {
			return
		}
		action := in.Text()
		if action == "4" {
			fmt.Println("Всего:", len(parking))
			var plates []string
			for p := range parking {
				plates = append(plates, p)
			}
			sort.Strings(plates)
			for _, p := range plates {
				fmt.Println(parking[p], "—", p)
			}
			continue
		}
		if action != "1" && action != "2" && action != "3" {
			fmt.Println("Неизвестная команда")
			continue
		}
		fmt.Println("1 Автомобиль | 2 Мотоцикл | 3 Прицеп")
		if !in.Scan() {
			return
		}
		kind := in.Text()
		rule, ok := rules[kind]
		if !ok {
			fmt.Println("Неизвестный тип")
			continue
		}
		fmt.Println("Номер (А055АЕ 54 / 1234АВ 54 / АВ1234 54):")
		if !in.Scan() {
			return
		}
		number := in.Text()
		if result := check(rule, number, regions); result != "OK" {
			fmt.Println("Ошибка:", result)
			continue
		}
		_, exists := parking[number]
		switch {
		case action == "1":
			fmt.Println("OK")
		case action == "2" && exists:
			fmt.Println("Уже на парковке")
		case action == "2":
			parking[number] = names[kind]
			fmt.Println("Въезд")
		case !exists:
			fmt.Println("Номер не найден")
		default:
			delete(parking, number)
			fmt.Println("Выезд")
		}
	}
}
