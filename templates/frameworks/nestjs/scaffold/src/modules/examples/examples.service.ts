import { Injectable } from '@nestjs/common';
import { randomUUID } from 'node:crypto';
import { NotFoundAppException } from '../../common/exceptions/not-found-app.exception.js';
import { Example } from './entities/example.entity.js';

/**
 * In-memory example service. Swap for a real repository (TypeORM/Prisma)
 * once a problem needs real persistence.
 */
@Injectable()
export class ExamplesService {
  private readonly items = new Map<string, Example>();

  findAll(): Example[] {
    return Array.from(this.items.values());
  }

  findOne(id: string): Example {
    const item = this.items.get(id);
    if (!item) {
      throw new NotFoundAppException(`Resource with id ${id} not found`);
    }
    return item;
  }

  create(name: string): Example {
    const item: Example = { id: randomUUID(), name, createdAt: new Date() };
    this.items.set(item.id, item);
    return item;
  }

  remove(id: string): void {
    if (!this.items.has(id)) {
      throw new NotFoundAppException(`Resource with id ${id} not found`);
    }
    this.items.delete(id);
  }
}
