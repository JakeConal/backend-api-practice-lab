import { INestApplication, ValidationPipe } from '@nestjs/common';
import { Test, TestingModule } from '@nestjs/testing';
import request from 'supertest';
import type { App } from 'supertest/types';
import { AllExceptionsFilter } from '../src/common/filters/all-exceptions.filter.js';
import { AppModule } from '../src/app.module.js';

describe('Examples API (e2e)', () => {
  let app: INestApplication<App>;

  beforeEach(async () => {
    const moduleFixture: TestingModule = await Test.createTestingModule({
      imports: [AppModule],
    }).compile();

    app = moduleFixture.createNestApplication();
    app.useGlobalPipes(new ValidationPipe({ whitelist: true, forbidNonWhitelisted: true }));
    app.useGlobalFilters(new AllExceptionsFilter());
    await app.init();
  });

  afterEach(async () => {
    await app.close();
  });

  it('GET /health returns ok', async () => {
    const res = await request(app.getHttpServer()).get('/health').expect(200);
    expect(res.body).toEqual({ status: 'ok' });
  });

  it('POST /examples then GET /examples/:id round-trips', async () => {
    const createRes = await request(app.getHttpServer())
      .post('/examples')
      .send({ name: 'test' })
      .expect(201);

    expect(createRes.body.name).toBe('test');
    expect(createRes.body.id).toBeDefined();

    await request(app.getHttpServer())
      .get(`/examples/${createRes.body.id}`)
      .expect(200)
      .expect((res) => {
        expect(res.body.id).toBe(createRes.body.id);
      });
  });

  it('POST /examples with blank name returns 400 with error envelope', async () => {
    const res = await request(app.getHttpServer()).post('/examples').send({ name: '' }).expect(400);
    expect(res.body.error.code).toBe('VALIDATION_ERROR');
  });

  it('GET /examples/:id for unknown id returns 404 with error envelope', async () => {
    const res = await request(app.getHttpServer()).get('/examples/does-not-exist').expect(404);
    expect(res.body.error.code).toBe('NOT_FOUND');
  });

  it('DELETE /examples/:id then GET returns 404', async () => {
    const createRes = await request(app.getHttpServer())
      .post('/examples')
      .send({ name: 'to-delete' })
      .expect(201);

    await request(app.getHttpServer()).delete(`/examples/${createRes.body.id}`).expect(204);
    await request(app.getHttpServer()).get(`/examples/${createRes.body.id}`).expect(404);
  });
});
