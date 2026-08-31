// Package service holds business logic, independent of the HTTP layer.
package service

import (
	"time"

	"github.com/google/uuid"
	"github.com/practice/scaffold/internal/model"
	"github.com/practice/scaffold/internal/store"
)

type ExampleService struct {
	store store.ExampleStore
}

func NewExampleService(s store.ExampleStore) *ExampleService {
	return &ExampleService{store: s}
}

func (s *ExampleService) List() ([]model.ExampleResource, error) {
	return s.store.List()
}

func (s *ExampleService) Get(id string) (model.ExampleResource, error) {
	return s.store.Get(id)
}

func (s *ExampleService) Create(name string) (model.ExampleResource, error) {
	r := model.ExampleResource{
		ID:        uuid.NewString(),
		Name:      name,
		CreatedAt: time.Now().UTC(),
	}
	return s.store.Create(r)
}

func (s *ExampleService) Delete(id string) error {
	return s.store.Delete(id)
}
