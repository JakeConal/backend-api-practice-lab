import { Body, Controller, Delete, Get, HttpCode, HttpStatus, Param, Post } from '@nestjs/common';
import { CreateExampleDto } from './dto/create-example.dto.js';
import { Example } from './entities/example.entity.js';
import { ExamplesService } from './examples.service.js';

@Controller('examples')
export class ExamplesController {
  constructor(private readonly examplesService: ExamplesService) {}

  @Get()
  findAll(): Example[] {
    return this.examplesService.findAll();
  }

  @Get(':id')
  findOne(@Param('id') id: string): Example {
    return this.examplesService.findOne(id);
  }

  @Post()
  @HttpCode(HttpStatus.CREATED)
  create(@Body() dto: CreateExampleDto): Example {
    return this.examplesService.create(dto.name);
  }

  @Delete(':id')
  @HttpCode(HttpStatus.NO_CONTENT)
  remove(@Param('id') id: string): void {
    this.examplesService.remove(id);
  }
}
