// Package handler wires HTTP routes to services. Handlers stay thin:
// decode request, call a service, encode response.
package handler

import (
	"encoding/json"
	"errors"
	"net/http"

	"github.com/go-chi/chi/v5"
	"github.com/go-chi/chi/v5/middleware"
	"github.com/practice/scaffold/internal/httpx"
	"github.com/practice/scaffold/internal/service"
	"github.com/practice/scaffold/internal/store"
)

// NewRouter builds the full route table. Swap the in-memory store for a
// real one (Postgres, etc.) once the problem needs real persistence.
func NewRouter() http.Handler {
	exampleStore := store.NewMemoryExampleStore()
	exampleSvc := service.NewExampleService(exampleStore)

	r := chi.NewRouter()
	r.Use(middleware.Logger)
	r.Use(middleware.Recoverer)

	r.Get("/health", healthHandler)

	r.Route("/examples", func(r chi.Router) {
		r.Get("/", listExamplesHandler(exampleSvc))
		r.Post("/", createExampleHandler(exampleSvc))
		r.Get("/{id}", getExampleHandler(exampleSvc))
		r.Delete("/{id}", deleteExampleHandler(exampleSvc))
	})

	return r
}

func healthHandler(w http.ResponseWriter, r *http.Request) {
	httpx.WriteJSON(w, http.StatusOK, map[string]string{"status": "ok"})
}

type createExampleRequest struct {
	Name string `json:"name"`
}

func listExamplesHandler(svc *service.ExampleService) http.HandlerFunc {
	return func(w http.ResponseWriter, r *http.Request) {
		items, err := svc.List()
		if err != nil {
			httpx.WriteError(w, http.StatusInternalServerError, "INTERNAL_ERROR", err.Error(), nil)
			return
		}
		httpx.WriteJSON(w, http.StatusOK, items)
	}
}

func createExampleHandler(svc *service.ExampleService) http.HandlerFunc {
	return func(w http.ResponseWriter, r *http.Request) {
		var req createExampleRequest
		if err := json.NewDecoder(r.Body).Decode(&req); err != nil || req.Name == "" {
			httpx.WriteError(w, http.StatusBadRequest, "VALIDATION_ERROR", "name is required", nil)
			return
		}
		created, err := svc.Create(req.Name)
		if err != nil {
			httpx.WriteError(w, http.StatusInternalServerError, "INTERNAL_ERROR", err.Error(), nil)
			return
		}
		httpx.WriteJSON(w, http.StatusCreated, created)
	}
}

func getExampleHandler(svc *service.ExampleService) http.HandlerFunc {
	return func(w http.ResponseWriter, r *http.Request) {
		id := chi.URLParam(r, "id")
		item, err := svc.Get(id)
		if err != nil {
			if errors.Is(err, store.ErrNotFound) {
				httpx.WriteError(w, http.StatusNotFound, "NOT_FOUND", "resource not found", nil)
				return
			}
			httpx.WriteError(w, http.StatusInternalServerError, "INTERNAL_ERROR", err.Error(), nil)
			return
		}
		httpx.WriteJSON(w, http.StatusOK, item)
	}
}

func deleteExampleHandler(svc *service.ExampleService) http.HandlerFunc {
	return func(w http.ResponseWriter, r *http.Request) {
		id := chi.URLParam(r, "id")
		if err := svc.Delete(id); err != nil {
			if errors.Is(err, store.ErrNotFound) {
				httpx.WriteError(w, http.StatusNotFound, "NOT_FOUND", "resource not found", nil)
				return
			}
			httpx.WriteError(w, http.StatusInternalServerError, "INTERNAL_ERROR", err.Error(), nil)
			return
		}
		w.WriteHeader(http.StatusNoContent)
	}
}
