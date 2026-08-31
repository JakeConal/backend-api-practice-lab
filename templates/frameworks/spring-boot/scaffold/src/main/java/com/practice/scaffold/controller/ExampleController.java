package com.practice.scaffold.controller;

import com.practice.scaffold.dto.ExampleCreateRequest;
import com.practice.scaffold.dto.ExampleResponse;
import com.practice.scaffold.service.ExampleService;
import jakarta.validation.Valid;
import lombok.RequiredArgsConstructor;
import org.springframework.http.HttpStatus;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.*;

import java.util.List;
import java.util.UUID;

@RestController
@RequestMapping("/examples")
@RequiredArgsConstructor
public class ExampleController {

    private final ExampleService service;

    @GetMapping
    public List<ExampleResponse> list() {
        return service.list();
    }

    @GetMapping("/{id}")
    public ExampleResponse get(@PathVariable UUID id) {
        return service.get(id);
    }

    @PostMapping
    @ResponseStatus(HttpStatus.CREATED)
    public ExampleResponse create(@Valid @RequestBody ExampleCreateRequest request) {
        return service.create(request.name());
    }

    @DeleteMapping("/{id}")
    public ResponseEntity<Void> delete(@PathVariable UUID id) {
        service.delete(id);
        return ResponseEntity.noContent().build();
    }
}
