import { IsString, Length } from 'class-validator';

export class CreateExampleDto {
  @IsString()
  @Length(1, 200)
  name!: string;
}
