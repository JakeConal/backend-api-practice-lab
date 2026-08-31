import {
  ArgumentsHost,
  Catch,
  ExceptionFilter,
  HttpException,
  HttpStatus,
} from '@nestjs/common';
import type { Response } from 'express';
import { NotFoundAppException } from '../exceptions/not-found-app.exception.js';

/**
 * Maps every thrown exception to the shared error envelope used across
 * every problem's API contract (see docs/api-spec-guidelines.md).
 */
@Catch()
export class AllExceptionsFilter implements ExceptionFilter {
  catch(exception: unknown, host: ArgumentsHost): void {
    const ctx = host.switchToHttp();
    const response = ctx.getResponse<Response>();

    if (exception instanceof NotFoundAppException) {
      response.status(HttpStatus.NOT_FOUND).json({
        error: { code: 'NOT_FOUND', message: exception.message, details: {} },
      });
      return;
    }

    if (exception instanceof HttpException) {
      const status = exception.getStatus();
      const body = exception.getResponse();
      const message =
        typeof body === 'string'
          ? body
          : ((body as { message?: string | string[] }).message ?? exception.message);
      const details =
        typeof body === 'object' && body !== null ? (body as Record<string, unknown>) : {};

      response.status(status).json({
        error: {
          code: status === HttpStatus.BAD_REQUEST ? 'VALIDATION_ERROR' : 'HTTP_ERROR',
          message: Array.isArray(message) ? message.join(', ') : message,
          details,
        },
      });
      return;
    }

    response.status(HttpStatus.INTERNAL_SERVER_ERROR).json({
      error: {
        code: 'INTERNAL_ERROR',
        message: exception instanceof Error ? exception.message : 'Unexpected error',
        details: {},
      },
    });
  }
}
