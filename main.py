from build.lib.RestTemplate import RestTemplate

rest_template = RestTemplate()

print(rest_template.get("https://www.google.com", "", {}))

