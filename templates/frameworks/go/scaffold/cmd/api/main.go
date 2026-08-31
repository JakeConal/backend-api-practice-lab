// Package main wires config, dependencies, router, and starts the HTTP server.
package main

import (
	"log"
	"net/http"
	"os"

	"github.com/practice/scaffold/internal/config"
	"github.com/practice/scaffold/internal/handler"
)

func main() {
	cfg := config.Load()

	mux := handler.NewRouter()

	addr := ":" + cfg.Port
	log.Printf("listening on %s (env=%s)", addr, cfg.Env)
	if err := http.ListenAndServe(addr, mux); err != nil {
		log.Fatal(err)
		os.Exit(1)
	}
}
