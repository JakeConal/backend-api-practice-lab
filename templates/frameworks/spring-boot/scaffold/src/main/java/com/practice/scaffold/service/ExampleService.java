package com.practice.scaffold.service;

import com.practice.scaffold.dto.ExampleResponse;
import com.practice.scaffold.entity.ExampleEntity;
import com.practice.scaffold.exception.ResourceNotFoundException;
import com.practice.scaffold.repository.ExampleRepository;
import lombok.RequiredArgsConstructor;
import org.springframework.stereotype.Service;

import java.util.List;
import java.util.UUID;

@Service
@RequiredArgsConstructor
public class ExampleService {

    private final ExampleRepository repository;

    public List<ExampleResponse> list() {
        return repository.findAll().stream().map(ExampleResponse::from).toList();
    }

    public ExampleResponse get(UUID id) {
        return repository.findById(id)
                .map(ExampleResponse::from)
                .orElseThrow(() -> new ResourceNotFoundException("Resource with id " + id + " not found"));
    }

    public ExampleResponse create(String name) {
        ExampleEntity saved = repository.save(new ExampleEntity(name));
        return ExampleResponse.from(saved);
    }

    public void delete(UUID id) {
        if (!repository.existsById(id)) {
            throw new ResourceNotFoundException("Resource with id " + id + " not found");
        }
        repository.deleteById(id);
    }
}
