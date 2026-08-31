// Package store defines persistence interfaces + implementations.
// Handlers/services depend on the interface, not a concrete backend, so
// they can be tested against an in-memory fake without a real database.
package store

import (
	"errors"
	"sync"

	"github.com/practice/scaffold/internal/model"
)

var ErrNotFound = errors.New("resource not found")

type ExampleStore interface {
	List() ([]model.ExampleResource, error)
	Get(id string) (model.ExampleResource, error)
	Create(r model.ExampleResource) (model.ExampleResource, error)
	Delete(id string) error
}

// MemoryExampleStore is an in-memory ExampleStore, useful for tests and as
// a starting point before wiring a real database.
type MemoryExampleStore struct {
	mu    sync.RWMutex
	items map[string]model.ExampleResource
}

func NewMemoryExampleStore() *MemoryExampleStore {
	return &MemoryExampleStore{items: make(map[string]model.ExampleResource)}
}

func (s *MemoryExampleStore) List() ([]model.ExampleResource, error) {
	s.mu.RLock()
	defer s.mu.RUnlock()
	out := make([]model.ExampleResource, 0, len(s.items))
	for _, v := range s.items {
		out = append(out, v)
	}
	return out, nil
}

func (s *MemoryExampleStore) Get(id string) (model.ExampleResource, error) {
	s.mu.RLock()
	defer s.mu.RUnlock()
	v, ok := s.items[id]
	if !ok {
		return model.ExampleResource{}, ErrNotFound
	}
	return v, nil
}

func (s *MemoryExampleStore) Create(r model.ExampleResource) (model.ExampleResource, error) {
	s.mu.Lock()
	defer s.mu.Unlock()
	s.items[r.ID] = r
	return r, nil
}

func (s *MemoryExampleStore) Delete(id string) error {
	s.mu.Lock()
	defer s.mu.Unlock()
	if _, ok := s.items[id]; !ok {
		return ErrNotFound
	}
	delete(s.items, id)
	return nil
}
