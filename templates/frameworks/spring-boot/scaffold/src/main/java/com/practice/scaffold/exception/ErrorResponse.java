package com.practice.scaffold.exception;

import java.time.Instant;
import java.util.Map;

/**
 * Shared error envelope used across every problem's API contract.
 * See docs/api-spec-guidelines.md in the repo root.
 */
public record ErrorResponse(ErrorBody error) {

    public record ErrorBody(String code, String message, Map<String, Object> details, Instant timestamp) {
    }

    public static ErrorResponse of(String code, String message) {
        return new ErrorResponse(new ErrorBody(code, message, Map.of(), Instant.now()));
    }

    public static ErrorResponse of(String code, String message, Map<String, Object> details) {
        return new ErrorResponse(new ErrorBody(code, message, details, Instant.now()));
    }
}
