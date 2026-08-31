import { Test, TestingModule } from '@nestjs/testing';
import { NotFoundAppException } from '../../common/exceptions/not-found-app.exception.js';
import { ExamplesService } from './examples.service.js';

describe('ExamplesService', () => {
  let service: ExamplesService;

  beforeEach(async () => {
    const module: TestingModule = await Test.createTestingModule({
      providers: [ExamplesService],
    }).compile();

    service = module.get(ExamplesService);
  });

  it('creates and finds a resource', () => {
    const created = service.create('test');
    expect(created.id).toBeDefined();
    expect(service.findOne(created.id)).toEqual(created);
  });

  it('throws NotFoundAppException for unknown id', () => {
    expect(() => service.findOne('missing')).toThrow(NotFoundAppException);
  });

  it('removes a resource', () => {
    const created = service.create('to-delete');
    service.remove(created.id);
    expect(() => service.findOne(created.id)).toThrow(NotFoundAppException);
  });
});
