package main

import "strings"

type Rule interface{ Mask() string }
type Car struct{}
type Motorcycle struct{}
type Trailer struct{}

func (Car) Mask() string        { return "LDDDLL" }
func (Motorcycle) Mask() string { return "DDDDLL" }
func (Trailer) Mask() string    { return "LLDDDD" }

var rules = map[string]Rule{"1": Car{}, "2": Motorcycle{}, "3": Trailer{}}

func check(rule Rule, number string, regions map[string]bool) string {
	body, region, ok := strings.Cut(number, " ")
	serial := []rune(body)
	mask := rule.Mask()
	if !ok || len(serial) != len(mask) {
		return "Формат"
	}
	nonzero := false
	for i, c := range serial {
		if mask[i] == 'L' {
			if !strings.ContainsRune("АВЕКМНОРСТУХ", c) {
				return "Буква"
			}
		} else {
			if c < '0' || c > '9' {
				return "Цифра"
			}
			if c != '0' {
				nonzero = true
			}
		}
	}
	if !nonzero {
		return "Нулевая серия"
	}
	if !regions[region] {
		return "Регион"
	}
	return "OK"
}
