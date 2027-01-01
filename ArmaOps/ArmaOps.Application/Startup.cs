using ArmaOps.Application.Example.Services;
using ArmaOps.Application.Example.ViewModels;
using Microsoft.Extensions.DependencyInjection;

namespace ArmaOps.Application
{
    public static class Startup
    {
        public static void ConfigureApplication(this IServiceCollection services)
        {
            services.AddScoped<IExampleViewModel, ExampleViewModel>();
            services.AddTransient<IExampleCellViewModel, ExampleCellViewModel>();
            services.AddTransient<IExampleService, ExampleService>();
        }
    }
}
