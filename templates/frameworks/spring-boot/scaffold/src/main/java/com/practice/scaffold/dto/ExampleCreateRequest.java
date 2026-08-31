package com.practice.scaffold.dto;

import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.Size;

public record ExampleCreateRequest(
        @NotBlank @Size(min = 1, max = 200) String name
) {
}
