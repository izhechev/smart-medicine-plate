FROM node:16

# Create app directory
WORKDIR /app

# Copy app dependencies
COPY package*.json ./
# Install app dependencies
RUN npm install

# Bundle app source
COPY /src /app/src

# Run backend
CMD [ "node", "./src/main.js" ]