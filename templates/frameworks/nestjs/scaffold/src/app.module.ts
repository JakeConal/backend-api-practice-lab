import { Module } from '@nestjs/common';
import { HealthController } from './health.controller.js';
import { ExamplesModule } from './modules/examples/examples.module.js';

@Module({
  imports: [ExamplesModule],
  controllers: [HealthController],
  providers: [],
})
export class AppModule {}
