package com.practice.scaffold;

import org.springframework.boot.SpringApplication;

public class TestScaffoldApplication {

	public static void main(String[] args) {
		SpringApplication.from(ScaffoldApplication::main).with(TestcontainersConfiguration.class).run(args);
	}

}
