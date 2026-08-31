// Package model holds domain structs shared across handler/service/store.
package model

import "time"

// Example placeholder resource — replace with the problem's real domain
// type(s) once you start implementing.
type ExampleResource struct {
	ID        string    `json:"id"`
	Name      string    `json:"name"`
	CreatedAt time.Time `json:"created_at"`
}
