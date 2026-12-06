# Lights

## Types
1. Directional
1. Point
1. Spot

### Directional
A directional light is defined by the following fields:
1. normalized direction (vec3f)
1. color (vec3f)

Directional lights are good for things like the sun.

### Point
You could use the inverse square law to make light drop off based on distance with:

```1/(distance * distance)```

but this does not give control over the light, instead see below.

A Point light is defined by the following fields:
1. position (vec3f)
1. color (vec3f)
1. constant_attenuation (float) [0,1]
1. linear_attenuation (float) [0,1]
1. exponential_attenuation (float) [0,1]
1. radius (float) - calculated based on fields above

A constant factor, a linear factor and an exponential factor. The physically accurate formula is achieved when setting the constant and linear factors to zero and the exponential factor to 1. You may find it useful to set the constant factor to 1 and the other two factors to a much smaller fraction. When setting the constant factor to one you basically guarantee that the strength of light will reach maximum (actually, what you configure it to be in the program) at distance zero and will decrease as distance grows because the denominator will become greater than one. As you fine tune the linear and exponential factors you will reach the desired effect of light which rapidly or slowly fades with distance.

The distance from the light to the surface position:

```distance = length(world_position - light_position)```

The formula for calculating the attenuated color of the light based on the distance:

```attenuated_color = color / (constant_attenuation + linear_attenuation * distance + exponential_attenuation * distance * distance)```

The radius that the point light is effective in can be calculated, which could be used to create the sphere and render backfaces when performing the lighting pass. Without the sphere, a check between the distance of the light to the world position and the radius of the light could be used to not light pixels that are outside the sphere of the light, use sqaured distances when comparing.

    // Finds the optimal radius for a point light, allowing the maximum
    // channel of the light color to drop below 1/256 right at the edge

    const float maxChannel = max(max(light.color.r, light.color.b), light.color.b)
    const float c = light.ConstantAttenuation;
    const float l = light.LinearAttenuation;
    const float e = light.QuadraticAttenuation;

    return -l + sqrt(l * l - 4 * e * (c - 256 * maxChannel))) / (2 * e);

### Spot
TBD

### References:
1. https://ogldev.org/www/tutorial20/tutorial20.html
1. https://vec3f.github.io/2014/09/24/deferred-shading-part-2/
