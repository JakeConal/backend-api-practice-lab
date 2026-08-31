package com.practice.scaffold.repository;

import com.practice.scaffold.entity.ExampleEntity;
import org.springframework.data.jpa.repository.JpaRepository;

import java.util.UUID;

public interface ExampleRepository extends JpaRepository<ExampleEntity, UUID> {
}
