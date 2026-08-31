package com.practice.scaffold.dto;

import com.practice.scaffold.entity.ExampleEntity;

import java.time.Instant;
import java.util.UUID;

public record ExampleResponse(UUID id, String name, Instant createdAt) {
    public static ExampleResponse from(ExampleEntity entity) {
        return new ExampleResponse(entity.getId(), entity.getName(), entity.getCreatedAt());
    }
}
