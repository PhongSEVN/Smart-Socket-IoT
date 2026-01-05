package com.backend.backend.config;

import io.swagger.v3.oas.models.OpenAPI;
import io.swagger.v3.oas.models.info.Info;
import org.springframework.context.annotation.Bean;
import org.springframework.context.annotation.Configuration;

@Configuration
public class OpenApiConfig {

    @Bean
    public OpenAPI smartHomeOpenAPI() {
        return new OpenAPI()
                .info(new Info().title("Smart Home API")
                        .description("API for Smart Home Application management")
                        .version("v1.0.0"));
    }
}
